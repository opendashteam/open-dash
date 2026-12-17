#include "SDLGPUGraphics.h"
#include "engine/utilities/log.h"

using namespace opendash::engine;

namespace opendash::platform
{

SDLGPUGraphics::~SDLGPUGraphics()
{
    gpu::releaseAllObjects();
    
    for (const auto& [_, circleBuffer] : circleBuffers_)
        gpu::release(circleBuffer);

    for (const auto& [_, circleBuffer] : outlineCircleBuffers_) {
        gpu::release(circleBuffer.vertexBuffer);
        gpu::release(circleBuffer.indexBuffer);
    }

    if (quadVertexBuffer_)
        gpu::release(quadVertexBuffer_);

    SDL_ReleaseWindowFromGPUDevice(device_, window_);
    SDL_DestroyGPUDevice(device_);
}

bool SDLGPUGraphics::beginDraw()
{
    assert(commandBuffer_ == nullptr);

    commandBuffer_ = gpu::acquireCommandBuffer();
    drawCommands_.clear();

    u32 w, h;

    SDL_GPUTexture* swapchainTexture;
    SDL_WaitAndAcquireGPUSwapchainTexture(commandBuffer_, window_, &swapchainTexture, &w, &h);

    if (!swapchainTexture) {
        SDL_CancelGPUCommandBuffer(commandBuffer_);
        commandBuffer_ = nullptr;
        return false;
    }

    SDL_GPUColorTargetInfo colorTargetInfo{};
    colorTargetInfo.texture = swapchainTexture;
    colorTargetInfo.load_op = SDL_GPU_LOADOP_CLEAR;
    colorTargetInfo.store_op = SDL_GPU_STOREOP_STORE;
    colorTargetInfo.clear_color = {0.0f, 0.0f, 0.0f, 1.0f};

    renderPass_ = SDL_BeginGPURenderPass(commandBuffer_, &colorTargetInfo, 1, nullptr);
    
    return true;
}

void SDLGPUGraphics::finishDraw()
{
    assert(commandBuffer_ != nullptr);
    assert(renderPass_ != nullptr);

    // Queue draw calls and draw them all
    // at the end of the pass
    for (auto& command : drawCommands_) {

        setPipeline(command.pipeline);
        pushUniform(command.uniformSlot, command.uniforms, command.uniformSize);
        setVertexBuffer(command.vertexBuffer);

        if (command.indexBuffer)
            setIndexBuffer(command.indexBuffer);
        
        if (command.texture && command.sampler)
            setFragmentSampler(command.texture, command.sampler);

        if (command.indexBuffer)
            drawIndexed(command.count, command.first, command.vertexOffset);
        else
            draw(command.count, command.first);

    }

    SDL_EndGPURenderPass(renderPass_);
    gpu::submit(commandBuffer_);
    commandBuffer_ = nullptr;
    renderPass_ = nullptr;
}

SDLGPUGraphics* SDLGPUGraphics::create(SDL_Window* window, GraphicsLibrary lib) {
    SDL_GPUShaderFormat format;
    const char* api;
    switch (lib) {
    case GraphicsLibrary::Vulkan:
        format = SDL_GPU_SHADERFORMAT_SPIRV;
        api = "vulkan";
        break;
    case GraphicsLibrary::Metal:
        format = SDL_GPU_SHADERFORMAT_MSL;
        api = "metal";
        break;
    case GraphicsLibrary::Direct3D12:
        format = SDL_GPU_SHADERFORMAT_DXIL;
        api = "direct3d12";
        break;
    default:
        assert(false && "invalid graphics api");
    }

    SDL_GPUDevice* device = SDL_CreateGPUDevice(format, true, api);
    if (!device) {
        log::err("Failed to create SDL_GPUDevice: {}", SDL_GetError());
        SDL_DestroyGPUDevice(device);
        return nullptr;
    }

    if (!SDL_ClaimWindowForGPUDevice(device, window)) {
        log::err("Failed to claim window for gpu device: {}", SDL_GetError());
        SDL_DestroyGPUDevice(device);
        return nullptr;
    }

    auto graphics = new SDLGPUGraphics;

    graphics->graphicsLibrary_ = lib;
    graphics->window_ = window;
    graphics->device_ = device;

    if (!graphics->init()) {
        delete graphics;
        return nullptr;
    }

    return graphics;
}

bool SDLGPUGraphics::init() {
    gpu::init(window_, device_, graphicsLibrary_);

    if (!setupPipelines()) {
        log::err("failed to setup graphics pipelines");
        return false;
    }

    quadVertexBuffer_ = gpu::createStaticGPUBuffer(sizeof(quadVerticies), SDL_GPU_BUFFERUSAGE_VERTEX, (void*)quadVerticies);
    if (!quadVertexBuffer_) {
        log::err("failed to create vertex buffer");
        return false;
    }

    // Disable v-sync
    // TODO: not hardcode this
    if (SDL_WindowSupportsGPUPresentMode(device_, window_, SDL_GPU_PRESENTMODE_MAILBOX))
        SDL_SetGPUSwapchainParameters(device_, window_, SDL_GPU_SWAPCHAINCOMPOSITION_SDR, SDL_GPU_PRESENTMODE_MAILBOX);

    return true;
}

bool SDLGPUGraphics::setupPipelines() {
    SDL_GPUShader* batchVertexShader          = gpu::loadShader("spriteBatch.vert",   SDL_GPU_SHADERSTAGE_VERTEX,   0, 2);
    SDL_GPUShader* spriteVertexShader         = gpu::loadShader("sprite.vert",        SDL_GPU_SHADERSTAGE_VERTEX,   0, 2);
    SDL_GPUShader* spriteFragmentShader       = gpu::loadShader("sprite.frag",        SDL_GPU_SHADERSTAGE_FRAGMENT, 1, 0);
    SDL_GPUShader* solidMeshVertexShader      = gpu::loadShader("solidMesh.vert",     SDL_GPU_SHADERSTAGE_VERTEX,   0, 2);
    SDL_GPUShader* solidMeshFragmentShader    = gpu::loadShader("solidMesh.frag",     SDL_GPU_SHADERSTAGE_FRAGMENT, 0, 0);
    SDL_GPUShader* circleVertexShader         = gpu::loadShader("circle.vert",        SDL_GPU_SHADERSTAGE_VERTEX,   0, 2);
    SDL_GPUShader* textureMeshVertexShader    = gpu::loadShader("textureMesh.vert",   SDL_GPU_SHADERSTAGE_VERTEX,   0, 2);
    SDL_GPUShader* textureMeshFragmentShader  = gpu::loadShader("textureMesh.frag",   SDL_GPU_SHADERSTAGE_FRAGMENT, 1, 0);
    SDL_GPUShader* outlineVertexShader        = gpu::loadShader("outline.vert",       SDL_GPU_SHADERSTAGE_VERTEX,   0, 2);
    SDL_GPUShader* outlineFragmentShader      = gpu::loadShader("outline.frag",       SDL_GPU_SHADERSTAGE_FRAGMENT, 0, 2);

    if (gpu::hasFailedLoadingShaders()) {
        gpu::releaseAllShaders();
        return false;
    }

    defaultSpritePipeline_ = gpu::createPipelines({
        .primitive = Primitive::TriangleStrip,
        .attributes = {
            {0, VertexFormat::Float2}
        },
        .vertexShader = spriteVertexShader,
        .fragmentShader = spriteFragmentShader,
        .includeMultiplicative = true
    });

    spriteBatchPipeline_ = gpu::createPipelines({
        .primitive = Primitive::TriangleList,
        .attributes = {
            {0, VertexFormat::Float2},
            {1, VertexFormat::Float2},
            {2, VertexFormat::Float4},
        },
        .vertexShader = batchVertexShader,
        .fragmentShader = spriteFragmentShader
    });

    circlePipeline_ = gpu::createPipelines({
        .primitive = Primitive::TriangleStrip,
        .attributes = {
            {0, VertexFormat::Float2}
        },
        .vertexShader = circleVertexShader,
        .fragmentShader = solidMeshFragmentShader
    });

    outlinePipeline_ = gpu::createPipelines({
        .primitive = Primitive::TriangleList,
        .attributes = {
            { 0, VertexFormat::Float2 }, // a_segStart
            { 1, VertexFormat::Float2 }, // a_segEnd
            { 2, VertexFormat::Float  }, // a_side
            { 3, VertexFormat::Float  }, // a_endpoint
        },
        .vertexShader = outlineVertexShader,
        .fragmentShader = outlineFragmentShader
    });

    solidMeshPipeline_ = gpu::createPipelines({
        .primitive = Primitive::TriangleList,
        .attributes = {
            {0, VertexFormat::Float2},
            {1, VertexFormat::UByte4_Norm},
            {2, VertexFormat::Float2}
        },
        .vertexShader = solidMeshVertexShader,
        .fragmentShader = solidMeshFragmentShader
    });

    textureMeshPipeline_ = gpu::createPipelines({
        .primitive = Primitive::TriangleList,
        .attributes = {
            {0, VertexFormat::Float2},
            {1, VertexFormat::UByte4_Norm},
            {2, VertexFormat::Float2}
        },
        .vertexShader = textureMeshVertexShader,
        .fragmentShader = textureMeshFragmentShader
    });

    gpu::releaseAllShaders();
    return !gpu::hasFailedLoadingPipelines();
}

}