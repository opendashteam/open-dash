#include "SDLGPUGraphics.h"
#include "types.h"
#include "../../../assets/shaders/common.h"

using namespace opendash::engine;

namespace opendash::platform
{

InternalMesh SDLGPUGraphics::meshCreate() {
    return new MeshContainer;
};

void SDLGPUGraphics::meshResize(InternalMesh rawMesh, u32 vertexCapacity) {
    auto mesh = (MeshContainer*)rawMesh;
    if (vertexCapacity <= mesh->vertexCapacity)
        return;

    u32 oldBufferSize = mesh->vertexCapacity * sizeof(MeshVertex);
    u32 newBufferSize = vertexCapacity * sizeof(MeshVertex);

    auto newVertexBuffer = gpu::createGPUBuffer(newBufferSize, SDL_GPU_BUFFERUSAGE_VERTEX);
    auto newUploadBuffer = gpu::createGPUUploadBuffer(newBufferSize);

    auto mappedData = gpu::mapBuffer(newUploadBuffer);

    if (mesh->vertexBuffer) {
        gpu::copyBuffer(nullptr, mesh->vertexBuffer, newVertexBuffer, oldBufferSize);
        memcpy(mappedData, mesh->mappedData, oldBufferSize);

        gpu::unmapBuffer(mesh->uploadBuffer);
        gpu::release(mesh->uploadBuffer);
        gpu::release(mesh->vertexBuffer);
    }

    mesh->vertexCapacity = vertexCapacity;
    mesh->vertexBuffer = newVertexBuffer;
    mesh->uploadBuffer = newUploadBuffer;
    mesh->mappedData = mappedData;
};

MeshVertex* SDLGPUGraphics::meshGetBuffer(InternalMesh mesh) {
    return (MeshVertex*)((MeshContainer*)mesh)->mappedData;
};

void SDLGPUGraphics::meshFlushBufferRange(InternalMesh rawMesh, u32 firstVertex, u32 vertexCount) {
    auto mesh = (MeshContainer*)rawMesh;
    if (!mesh->vertexBuffer || firstVertex >= mesh->vertexCapacity)
        return;

    vertexCount = std::min(vertexCount, mesh->vertexCapacity - firstVertex);
    u32 offset = firstVertex * sizeof(MeshVertex);

    gpu::uploadBufferData(nullptr, mesh->uploadBuffer, mesh->vertexBuffer, vertexCount * sizeof(MeshVertex), offset, offset);
};

void SDLGPUGraphics::meshDestroy(InternalMesh rawMesh) {
    auto mesh = (MeshContainer*)rawMesh;
    if (mesh->vertexBuffer) {
        gpu::unmapBuffer(mesh->uploadBuffer);
        gpu::release(mesh->uploadBuffer);
        gpu::release(mesh->vertexBuffer);
    }
    delete mesh;
};

void SDLGPUGraphics::drawMesh(
    InternalMesh rawMesh,
    InternalTexture rawTexture,
    u32 vertexCount
) {
    auto mesh = (MeshContainer*)rawMesh;
    if (!mesh->vertexBuffer || vertexCount == 0)
        return;

    MeshUBO ubo { activeTransform_, Color4F::toVector(activeDrawColor_) };

    SDL_PushGPUVertexUniformData(commandBuffer_, UNIFORM_SLOT_MESH_UBO, &ubo, sizeof(ubo));
    if (rawTexture == nullptr)
        setPipeline(solidMeshPipeline_.get(activeBlendMode_));
    else {
        auto texture = (TextureContainer*)rawTexture;
        setPipeline(textureMeshPipeline_.get(activeBlendMode_));

        SDL_GPUTextureSamplerBinding textureBinding{};
        textureBinding.texture = texture->texture;
        // TODO: Customize wrap params
        textureBinding.sampler = gpu::fetchSampler(spriteBatchWrapParams);

        if (!textureBinding.sampler)
            return;

        SDL_BindGPUFragmentSamplers(renderPass_, 0, &textureBinding, 1);
    }
    
    setVertexBuffer(mesh->vertexBuffer);
    draw(vertexCount);
}

}