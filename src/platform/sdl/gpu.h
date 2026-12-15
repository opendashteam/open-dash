#pragma once

#include <SDL3/SDL.h>

#include "engine/core/types.h"
#include "../Window.h"
#include "types.h"

/*
    This file contains SDL_GPU helper functions.
    It is only to be included from SDL related source files!!
*/

namespace opendash::platform::gpu {

    extern SDL_GPUDevice* device;

    void init(
        SDL_Window* window,
        SDL_GPUDevice* device,
        GraphicsLibrary library
    );

    // DRAW HELPERS //

    void draw(int count);
    
    // SHADER HELPERS //

    SDL_GPUShader* loadShader(const std::string& path, SDL_GPUShaderStage stage, engine::u32 numSamplers, engine::u32 numUniformBuffers);

    engine::platform::Pipelines createPipelines(const engine::platform::PipelineOptions& options);

    bool hasFailedLoadingShaders();
    bool hasFailedLoadingPipelines();

    void releaseAllShaders();
    void releaseAllObjects();

    
    // BUFFER HELPERS //

    SDL_GPUBuffer* createGPUBuffer(engine::u32 size, SDL_GPUBufferUsageFlags usage);
    SDL_GPUTransferBuffer* createGPUUploadBuffer(engine::u32 size, void* data = nullptr);
    SDL_GPUBuffer* createStaticGPUBuffer(engine::u32 size, SDL_GPUBufferUsageFlags usage, void* data);

    inline void* mapBuffer(SDL_GPUTransferBuffer* buffer) {
        return SDL_MapGPUTransferBuffer(device, buffer, false);
    }

    inline void unmapBuffer(SDL_GPUTransferBuffer* buffer) {
        SDL_UnmapGPUTransferBuffer(device, buffer);
    }

    void uploadBufferData(
        SDL_GPUCommandBuffer* cbuffer,
        SDL_GPUTransferBuffer* src,
        SDL_GPUBuffer* dst,
        engine::u32 size,
        engine::u32 srcOffset = 0,
        engine::u32 dstOffset = 0
    );

    void copyBuffer(
        SDL_GPUCommandBuffer* cbuffer,
        SDL_GPUBuffer* src,
        SDL_GPUBuffer* dst,
        engine::u32 size,
        engine::u32 srcOffset = 0,
        engine::u32 dstOffset = 0
    );

    SDL_GPUSampler* fetchSampler(const engine::TextureWrapParameters& params);

    inline SDL_GPUCommandBuffer* acquireCommandBuffer() { return SDL_AcquireGPUCommandBuffer(device); }
    inline void submit(SDL_GPUCommandBuffer* cbuffer) { SDL_SubmitGPUCommandBuffer(cbuffer); }


    // RELEASE HELPERS //

    inline void release(SDL_GPUTransferBuffer* buffer) { SDL_ReleaseGPUTransferBuffer(device, buffer); }
    inline void release(SDL_GPUBuffer* buffer) { SDL_ReleaseGPUBuffer(device, buffer); }
    inline void release(SDL_GPUTexture* texture) { SDL_ReleaseGPUTexture(device, texture); }
    inline void release(SDL_GPUShader* shader) { SDL_ReleaseGPUShader(device, shader); }
    inline void release(SDL_GPUGraphicsPipeline* pipeline) { SDL_ReleaseGPUGraphicsPipeline(device, pipeline); }

};