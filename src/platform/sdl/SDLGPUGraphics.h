#pragma once

#include "engine/core/Graphics.h"
#include "../Window.h"
#include "engine/core/types.h"
#include "gpu.h"
#include "types.h"

/*
    Because this header file includes SDL, it is important
    to include this header file from Window.cpp or
    other related files only.
*/
#include <SDL3/SDL.h>

namespace opendash::platform
{

struct OutlineMeshBuffers {
    SDL_GPUBuffer* vertexBuffer;
    SDL_GPUBuffer* indexBuffer;
    engine::u32 indexCount;
};

class SDLGPUGraphics : public engine::Graphics
{
public:
    ~SDLGPUGraphics();

    bool beginDraw() override;
    void finishDraw() override;
    
    // GLOBAL STATE //
    void setBlendMode(const engine::BlendMode& blendMode) override;
    void setTransform(const glm::mat4& transform) override;

    void setViewProjectionMatrix(const glm::mat4& viewProjection) override;

    engine::InternalTexture textureCreate(
        engine::u32 width,
        engine::u32 height,
        TextureFormat format,
        void* data
    ) override;

    void textureDestroy(engine::InternalTexture texture) override;

    engine::InternalSpriteBatch spriteBatchCreate() override;
    void spriteBatchResize(engine::InternalSpriteBatch batch, engine::u32 spriteCount) override;
    void spriteBatchSetSprite(
        engine::InternalSpriteBatch batch,
        engine::u32 spriteIndex,
        const glm::mat3& textureTransform,
        const engine::Color4F& color
    ) override;
    void spriteBatchDestroy(engine::InternalSpriteBatch batch) override;

    engine::InternalMesh meshCreate() override;
    void meshResize(engine::InternalMesh mesh, engine::u32 vertexCount) override;
    engine::MeshVertex* meshGetBuffer(engine::InternalMesh mesh) override;
    void meshFlushBufferRange(engine::InternalMesh mesh, engine::u32 firstVertex, engine::u32 vertexCount) override;
    void meshDestroy(engine::InternalMesh mesh) override;

    void drawMesh(
        engine::InternalMesh mesh,
        const engine::Color4F& globalColor,
        engine::InternalTexture rawTexture,
        engine::u32 vertexCount,
        bool blending
    ) override;

    void drawSprite(
        engine::InternalTexture texture,
        const glm::mat3& textureTransform,
        const engine::Color4F& color,
        const engine::TextureWrapParameters& wrapParams,
        engine::BlendMode blendMode
    ) override;

    void drawSpriteBatch(
        engine::InternalSpriteBatch raw,
        engine::InternalTexture rawTexture,
        const engine::Color4F& globalColor,
        bool blending,
        engine::u32 count
    ) override;

    void drawFilledCircle(
        const engine::Color4F& color,
        engine::u32 segments
    ) override;

    void drawOutlineCircle(
        const engine::Color4F& color,
        engine::u32 segments,
        engine::u32 lineWidthPx,
        bool blending
    ) override;

public:
    static SDLGPUGraphics* create(SDL_Window* window, GraphicsLibrary library);

private:
    bool init();

    bool setupPipelines();

    OutlineMeshBuffers createOutlineCircleBuffers(engine::u32 segments);

private:
    GraphicsLibrary graphicsLibrary_;

    engine::u32 numTexturesAllocated_ = 0;

    SDL_Window* window_ = nullptr;
    SDL_GPUDevice* device_ = nullptr;

    SDL_GPUBuffer* quadVertexBuffer_ = nullptr;

    // DRAW PASS VARIABLES //
    SDL_GPUCommandBuffer* commandBuffer_ = nullptr;
    SDL_GPURenderPass* renderPass_ = nullptr;

    // PIPELINES //
    engine::platform::Pipelines defaultSpritePipeline_;
    engine::platform::Pipelines spriteBatchPipeline_;
    engine::platform::Pipelines circlePipeline_;
    engine::platform::Pipelines outlineCirclePipeline_;

    engine::platform::Pipelines solidMeshPipeline_;
    engine::platform::Pipelines textureMeshPipeline_;

    // CACHE //
    std::unordered_map<engine::u32, SDL_GPUBuffer*>  circleBuffers_; // segment count, buffer
    std::unordered_map<engine::u32, OutlineMeshBuffers>  outlineCircleBuffers_; // segment count, buffers

    // GLOBAL STATE //
    engine::BlendMode activeBlendMode_ = engine::BlendMode::Normal;
    glm::mat4 activeTransform_ = {};
};

}