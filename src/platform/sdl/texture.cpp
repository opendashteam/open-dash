#include "SDLGPUGraphics.h"

using namespace opendash::engine;

namespace opendash::platform
{

InternalTexture SDLGPUGraphics::textureCreate(u32 width, u32 height, TextureFormat format, void* data) {
    SDL_GPUTextureFormat sdlFormat = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;

    SDL_GPUTextureCreateInfo textureInfo{};
    textureInfo.type = SDL_GPU_TEXTURETYPE_2D;
    textureInfo.format = sdlFormat;
    textureInfo.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER;
    textureInfo.width = width;
    textureInfo.height = height;
    textureInfo.layer_count_or_depth = 1;
    textureInfo.num_levels = 1;

    SDL_GPUTexture* texture = SDL_CreateGPUTexture(device_, &textureInfo);
    if (!texture)
        return nullptr;

    auto uploadBuffer = gpu::createGPUUploadBuffer(width * height * 4, data);   
    if (!uploadBuffer) {
        gpu::release(texture);
        return nullptr;
    }

    SDL_GPUCommandBuffer* uploadCmd = gpu::acquireCommandBuffer();
    SDL_GPUCopyPass* copyPass = SDL_BeginGPUCopyPass(uploadCmd);

    SDL_GPUTextureTransferInfo texTransferInfo{};
    texTransferInfo.transfer_buffer = uploadBuffer;

    SDL_GPUTextureRegion texRegion{};
    texRegion.texture = texture;
    texRegion.w = width;
    texRegion.h = height;
    texRegion.d = 1;

    SDL_UploadToGPUTexture(copyPass, &texTransferInfo, &texRegion, false);
    SDL_EndGPUCopyPass(copyPass);

    gpu::submit(uploadCmd);
    gpu::release(uploadBuffer);

    numTexturesAllocated_++;
    return (InternalTexture)new TextureContainer { texture, width, height };
}

void SDLGPUGraphics::textureDestroy(InternalTexture raw)
{
    numTexturesAllocated_--;

    auto texture = (TextureContainer*)raw;
    gpu::release(texture->texture);
    delete texture;
}

}