#include "SDLGPUGraphics.h"
#include "../../engine/utilities/MathUtils.h"
#include "../../../assets/shaders/common.h"
#include "../../engine/core/Director.h"

using namespace opendash::engine;

namespace opendash::platform
{

// void SDLGPUGraphics::drawLines(const std::vector<engine::Point> &points, engine::LineMode mode)
// {
//     OutlineMesh mesh = computeOutlineMeshFromPoints(points, mode);

//     SDL_GPUBuffer* vertex = gpu::createStaticGPUBuffer(
//         mesh.vertices.size() * sizeof(OutlineVertex),
//         SDL_GPU_BUFFERUSAGE_VERTEX,
//         mesh.vertices.data()
//     );

//     SDL_GPUBuffer* index = gpu::createStaticGPUBuffer(
//         mesh.indices.size() * sizeof(u32),
//         SDL_GPU_BUFFERUSAGE_INDEX,
//         mesh.indices.data()
//     );

//     DrawCommand cmd = {};

//     cmd.pipeline = outlinePipeline_.get(activeBlendMode_);
//     cmd.vertexBuffer = vertex;
//     cmd.indexBuffer = index;
//     cmd.count = (u32)mesh.indices.size();
    
//     OutlineUBO ubo{ activeTransform_, Color4F::toVector(activeDrawColor_), activeLineWidth_ / Director::get()->getScreenScale() };

//     pushUniformToCommand(cmd, UNIFORM_SLOT_OUTLINE_UBO, ubo);

//     drawCommands_.push_back(cmd);
// }

InternalMesh SDLGPUGraphics::lineMeshCreate(const std::vector<engine::Point> &points, engine::LineMode mode)
{
    OutlineMesh mesh = computeOutlineMeshFromPoints(points, mode);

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

    return new OutlineMeshBuffers(vertex, index, (u32)mesh.indices.size());
}

void SDLGPUGraphics::drawLineMesh(engine::InternalLineMesh mesh)
{
    auto& buffers = *(OutlineMeshBuffers*)mesh;

    OutlineUBO ubo{ activeTransform_, Color4F::toVector(activeDrawColor_), activeLineWidth_ / Director::get()->getScreenScale() };

    DrawCommand cmd = {};

    cmd.pipeline = outlinePipeline_.get(activeBlendMode_);
    cmd.vertexBuffer = buffers.vertexBuffer;
    cmd.indexBuffer = buffers.indexBuffer;
    cmd.count = buffers.indexCount;

    pushUniformToCommand(cmd, UNIFORM_SLOT_OUTLINE_UBO, ubo);

    drawCommands_.push_back(cmd);
}

void SDLGPUGraphics::lineMeshDestroy(engine::InternalLineMesh mesh)
{
    auto* buffers = (OutlineMeshBuffers*)mesh;
    gpu::release(buffers->indexBuffer);
    gpu::release(buffers->vertexBuffer);
    delete buffers;
}

}