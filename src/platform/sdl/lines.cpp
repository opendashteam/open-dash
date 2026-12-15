#include "SDLGPUGraphics.h"
#include "../../engine/utilities/MathUtils.h"
#include "../../../assets/shaders/common.h"
#include "../../engine/core/Director.h"

using namespace opendash::engine;

namespace opendash::platform
{

OutlineMeshBuffers SDLGPUGraphics::createOutlineBuffersFromPoints(const std::vector<engine::Point>& points, bool looped)
{
    OutlineMesh mesh = computeOutlineMeshFromPoints(points, looped ? LineMode::Loop : LineMode::List);

    SDL_GPUBuffer* vertex = gpu::createStaticGPUBuffer(
        mesh.vertices.size() * sizeof(OutlineVertex),
        SDL_GPU_BUFFERUSAGE_VERTEX,
        mesh.vertices.data()
    );

    SDL_GPUBuffer* index = gpu::createStaticGPUBuffer(
        mesh.indices.size() * sizeof(u32),
        SDL_GPU_BUFFERUSAGE_INDEX,
        mesh.indices.data()
    );

    return { vertex, index, (u32)mesh.indices.size() };
}

void SDLGPUGraphics::drawLines(const std::vector<engine::Point> &points, bool looped)
{
    OutlineMeshBuffers buffers = createOutlineBuffersFromPoints(points, looped);

    OutlineUBO ubo{ activeTransform_, Color4F::toVector(activeDrawColor_), activeLineWidth_ / Director::get()->getScreenScale() };

    setPipeline(outlinePipeline_.get(activeBlendMode_));
    pushUniform(UNIFORM_SLOT_OUTLINE_UBO, ubo);
    setIndexBuffer(buffers.indexBuffer);
    setVertexBuffer(buffers.vertexBuffer);
    drawIndexed(buffers.indexCount);
}

}