#include "SDLGPUGraphics.h"
#include "../../engine/utilities/MathUtils.h"
#include "../../../assets/shaders/common.h"
#include "../../engine/core/Director.h"
#include "types.h"

using namespace opendash::engine;

namespace opendash::platform
{

OutlineMeshBuffers SDLGPUGraphics::createOutlineCircleBuffers(u32 segments) {
    OutlineMesh mesh = computeOutlineCirclePoints(segments);

    SDL_GPUBuffer* vertexBuffer = gpu::createStaticGPUBuffer(
        mesh.vertices.size() * sizeof(OutlineVertex),
        SDL_GPU_BUFFERUSAGE_VERTEX,
        mesh.vertices.data()
    );

    SDL_GPUBuffer* indexBuffer = gpu::createStaticGPUBuffer(
        mesh.indices.size() * sizeof(u32),
        SDL_GPU_BUFFERUSAGE_INDEX,
        mesh.indices.data()
    );

    return { vertexBuffer, indexBuffer, (u32)mesh.indices.size() };
}

OutlineMeshBuffers SDLGPUGraphics::getOrCreateOutlineCircleBuffers(engine::u32 segments) {
    // Cache buffer per segment count lazily
    OutlineMeshBuffers buffers{};

    if (!outlineCircleBuffers_.contains(segments)) {
        buffers = createOutlineCircleBuffers(segments);

        outlineCircleBuffers_[segments] = buffers; // Cache it once created
    }
    else buffers = outlineCircleBuffers_[segments];

    return buffers;
}

SDL_GPUBuffer* SDLGPUGraphics::getOrCreateFilledCircleBuffer(engine::u32 segments) {
    // Cache buffer per segment count lazily
    SDL_GPUBuffer* buffer = nullptr;

    if (!circleBuffers_.contains(segments)) {
        auto points = computeCirclePoints(segments);
        buffer = gpu::createStaticGPUBuffer(points.size() * sizeof(Point), SDL_GPU_BUFFERUSAGE_VERTEX, (void*)points.data());

        circleBuffers_[segments] = buffer; // Cache it once created
    }
    else buffer = circleBuffers_[segments];

    return buffer;
}

void SDLGPUGraphics::drawFilledCircle(u32 segments)
{
    MeshUBO ubo = { activeTransform_, Color4F::toVector(activeDrawColor_) };

    DrawCommand cmd = {};

    cmd.pipeline = circlePipeline_.get(activeBlendMode_);
    cmd.vertexBuffer = getOrCreateFilledCircleBuffer(segments);
    cmd.count = segments;

    pushUniformToCommand(cmd, UNIFORM_SLOT_OUTLINE_UBO, ubo);

    drawCommands_.push_back(cmd);
}

void SDLGPUGraphics::drawOutlineCircle(engine::u32 segments) {
    auto buffers = getOrCreateOutlineCircleBuffers(segments);

    OutlineUBO ubo{ activeTransform_, Color4F::toVector(activeDrawColor_), activeLineWidth_ / Director::get()->getScreenScale() };

    DrawCommand cmd = {};

    cmd.pipeline = outlinePipeline_.get(activeBlendMode_);
    cmd.indexBuffer = buffers.indexBuffer;
    cmd.vertexBuffer = buffers.vertexBuffer;
    cmd.count = buffers.indexCount;
    
    pushUniformToCommand(cmd, UNIFORM_SLOT_OUTLINE_UBO, ubo);
}

}