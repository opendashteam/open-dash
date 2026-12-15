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

    setPipeline(circlePipeline_.get(activeBlendMode_));
    pushUniform(UNIFORM_SLOT_OUTLINE_CIRCLE_UBO, ubo);
    setVertexBuffer(getOrCreateFilledCircleBuffer(segments));
    draw(segments);
}

void SDLGPUGraphics::drawOutlineCircle(engine::u32 segments) {
    auto buffers = getOrCreateOutlineCircleBuffers(segments);

    OutlineCircleUBO ubo{ activeTransform_, Color4F::toVector(activeDrawColor_), activeLineWidth_ / Director::get()->getScreenScale() };

    setPipeline(outlineCirclePipeline_.get(activeBlendMode_));
    pushUniform(UNIFORM_SLOT_OUTLINE_CIRCLE_UBO, ubo);
    setIndexBuffer(buffers.indexBuffer);
    setVertexBuffer(buffers.vertexBuffer);
    drawIndexed(buffers.indexCount);
}

}