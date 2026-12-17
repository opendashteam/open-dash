#include "SDLGPUGraphics.h"
#include "types.h"
#include "../../../assets/shaders/common.h"

using namespace opendash::engine;

namespace opendash::platform
{

void SDLGPUGraphics::drawSprite(InternalTexture raw, const glm::mat3& textureTransform, const TextureWrapParameters& wrapParams) {

    auto texture = (TextureContainer*)raw;

    SpritePropertiesUBO ubo = { activeTransform_, textureTransform, Color4F::toVector(activeDrawColor_) };

    DrawCommand cmd = {};

    cmd.pipeline = defaultSpritePipeline_.get(activeBlendMode_);
    cmd.texture = texture->texture;
    cmd.sampler = gpu::fetchSampler(wrapParams);
    cmd.vertexBuffer = quadVertexBuffer_;
    cmd.count = 4;

    pushUniformToCommand(cmd, UNIFORM_SLOT_SPRITE_PROPERTIES, ubo);

    drawCommands_.push_back(cmd);
}

void SDLGPUGraphics::drawSpriteBatch(
    InternalSpriteBatch raw,
    InternalTexture rawTexture,
    u32 count
) {
    auto batch = (SpriteBatchContainer*)raw;
    if (batch->capacity == 0)
        return;

    if (batch->dirtyType == SpriteBatchDirtyType::Set) {
        auto cbuf = gpu::acquireCommandBuffer();

        for (u32 index : batch->dirtySpriteSet) {
            gpu::uploadBufferData(
                cbuf,
                batch->vertexUploadBuffer,
                batch->vertexBuffer,
                sizeof(SpriteQuadVertexSet),
                sizeof(SpriteQuadVertexSet) * index
            );
        }

        gpu::submit(cbuf);
    } else if (batch->dirtyType == SpriteBatchDirtyType::Range) {
        gpu::uploadBufferData(
            nullptr,
            batch->vertexUploadBuffer,
            batch->vertexBuffer,
            sizeof(SpriteQuadVertexSet) * (batch->dirtySpriteRangeEnd - batch->dirtySpriteRangeStart),
            sizeof(SpriteQuadVertexSet) * batch->dirtySpriteRangeStart
        );
    }

    auto texture = (TextureContainer*)rawTexture;
    SpriteBatchPropertiesUBO ubo = { activeTransform_, Color4F::toVector(activeDrawColor_) };

    DrawCommand cmd = {};

    cmd.pipeline = spriteBatchPipeline_.get(activeBlendMode_);
    cmd.vertexBuffer = batch->vertexBuffer;
    cmd.indexBuffer = batch->indexBuffer;
    cmd.texture = texture->texture;
    cmd.sampler = gpu::fetchSampler(spriteBatchWrapParams);
    cmd.count = count * 6;

    pushUniformToCommand(cmd, UNIFORM_SLOT_SPRITE_BATCH_PROPERTIES, ubo);

    drawCommands_.push_back(cmd);
}

InternalSpriteBatch SDLGPUGraphics::spriteBatchCreate() {
    return (InternalSpriteBatch)new SpriteBatchContainer;
}

void SDLGPUGraphics::spriteBatchResize(InternalSpriteBatch raw, u32 capacity) {
    auto batch = (SpriteBatchContainer*)raw;
    if (capacity <= batch->capacity)
        return;

    auto newVertexBuffer = gpu::createGPUBuffer(sizeof(SpriteQuadVertexSet) * capacity, SDL_GPU_BUFFERUSAGE_VERTEX);
    auto newIndexBuffer  = gpu::createGPUBuffer(sizeof(SpriteQuadIndexSet) * capacity,  SDL_GPU_BUFFERUSAGE_INDEX);

    if (batch->capacity > 0) {
        auto cbuf = gpu::acquireCommandBuffer();

        gpu::copyBuffer(
            cbuf,
            batch->vertexBuffer,
            newVertexBuffer,
            sizeof(SpriteQuadVertexSet) * batch->capacity,
            0, 0
        );
        gpu::copyBuffer(
            cbuf,
            batch->indexBuffer,
            newIndexBuffer,
            sizeof(SpriteQuadIndexSet) * batch->capacity,
            0, 0
        );

        gpu::submit(cbuf);

        gpu::unmapBuffer(batch->vertexUploadBuffer);
        gpu::release(batch->vertexUploadBuffer);
        gpu::release(batch->vertexBuffer);
        gpu::release(batch->indexBuffer);
    }

    u32 newIndiciesSize = (capacity - batch->capacity) * sizeof(SpriteQuadIndexSet);
    auto indexUploadBuffer = gpu::createGPUUploadBuffer(newIndiciesSize);
    auto indicies = (SpriteQuadIndexSet*)gpu::mapBuffer(indexUploadBuffer);

    // TODO: FIX CONTENTS OF UPLOAD BUFFER NOT BEING COPIED!!!!

    auto indexPtr = indicies;
    for (u32 i = batch->capacity; i < capacity; i++) {
        u32 vertexIndex = i * 4;
        (*indexPtr)[0] = vertexIndex + 0;
        (*indexPtr)[1] = vertexIndex + 1;
        (*indexPtr)[2] = vertexIndex + 2;
        (*indexPtr)[3] = vertexIndex + 1;
        (*indexPtr)[4] = vertexIndex + 3;
        (*indexPtr)[5] = vertexIndex + 2;
        indexPtr++;
    }

    gpu::unmapBuffer(indexUploadBuffer);
    gpu::uploadBufferData(NULL, indexUploadBuffer, newIndexBuffer, newIndiciesSize, 0, batch->capacity * sizeof(SpriteQuadIndexSet));
    gpu::release(indexUploadBuffer);

    batch->vertexUploadBuffer = gpu::createGPUUploadBuffer(sizeof(SpriteQuadVertexSet) * capacity);
    batch->vertexBufferMapped = (SpriteQuadVertexSet*)gpu::mapBuffer(batch->vertexUploadBuffer);
    batch->vertexBuffer = newVertexBuffer;
    batch->indexBuffer = newIndexBuffer;
    batch->capacity = capacity;
}

void SDLGPUGraphics::spriteBatchSetSprite(
    InternalSpriteBatch raw,
    u32 spriteIndex,
    const glm::mat3& textureTransform
) {
    auto batch = (SpriteBatchContainer*)raw;
    if (spriteIndex >= batch->capacity)
        return;

    auto quad = batch->vertexBufferMapped + spriteIndex;

    for (u32 i = 0; i < 4; i++) {
        glm::vec2 pos = { quadVerticies[i * 2 + 0], quadVerticies[i * 2 + 1] };

        (*quad)[i].color = Color4F::toVector(activeDrawColor_);
        (*quad)[i].position = glm::vec2(activeTransform_ * glm::vec4(pos, 0.0f, 1.0f));
        (*quad)[i].texCoord = glm::vec2(textureTransform * glm::vec3(pos, 1.0f));
    }

    if (batch->dirtyType == SpriteBatchDirtyType::None) {
        batch->dirtyType = SpriteBatchDirtyType::Set;
        batch->dirtySpriteRangeStart = spriteIndex;
        batch->dirtySpriteRangeEnd   = spriteIndex + 1;
    } else {
        batch->dirtySpriteRangeStart = std::min(batch->dirtySpriteRangeStart, spriteIndex);
        batch->dirtySpriteRangeEnd   = std::max(batch->dirtySpriteRangeEnd,   spriteIndex + 1);
    }

    if (batch->dirtyType == SpriteBatchDirtyType::Set) {
        if (batch->dirtySpriteSet.size() == DIRTY_SPRITE_SET_MAX_SIZE)
            batch->dirtyType = SpriteBatchDirtyType::Range;
        else
            batch->dirtySpriteSet.insert(spriteIndex);
    }
}

void SDLGPUGraphics::spriteBatchDestroy(InternalSpriteBatch raw) {
    auto batch = (SpriteBatchContainer*)raw;
    if (batch->capacity == 0)
        return;

    gpu::unmapBuffer(batch->vertexUploadBuffer);
    gpu::release(batch->vertexUploadBuffer);
    gpu::release(batch->vertexBuffer);
    gpu::release(batch->indexBuffer);
}

}