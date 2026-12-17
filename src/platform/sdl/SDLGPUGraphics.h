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

class SDLGPUGraphics : public engine::Graphics
{
public:
    ~SDLGPUGraphics();

    bool beginDraw() override;
    void finishDraw() override;
    
    // GLOBAL STATE //
    void setBlendMode(const engine::BlendMode& blendMode) override { activeBlendMode_ = blendMode; };
    void setTransform(const glm::mat4& transform) override { activeTransform_ = transform; };
    void setDrawColor(const engine::Color4F& drawColor) override { activeDrawColor_ = drawColor; };
    void setLineWidth(engine::u32 lineWidth) override { activeLineWidth_ = lineWidth; };

    void setViewProjectionMatrix(const glm::mat4& viewProjection) override;

    engine::InternalTexture textureCreate(engine::u32 width, engine::u32 height, TextureFormat format, void* data) override;

    void textureDestroy(engine::InternalTexture texture) override;

    engine::InternalSpriteBatch spriteBatchCreate() override;
    void spriteBatchResize(engine::InternalSpriteBatch batch, engine::u32 spriteCount) override;
    void spriteBatchSetSprite(engine::InternalSpriteBatch batch, engine::u32 spriteIndex, const glm::mat3& textureTransform) override;
    void spriteBatchDestroy(engine::InternalSpriteBatch batch) override;

    engine::InternalMesh meshCreate() override;
    void meshResize(engine::InternalMesh mesh, engine::u32 vertexCount) override;
    engine::MeshVertex* meshGetBuffer(engine::InternalMesh mesh) override;
    void meshFlushBufferRange(engine::InternalMesh mesh, engine::u32 firstVertex, engine::u32 vertexCount) override;
    void meshDestroy(engine::InternalMesh mesh) override;

    void drawMesh(engine::InternalMesh mesh, engine::InternalTexture rawTexture, engine::u32 vertexCount) override;

    void drawSprite(engine::InternalTexture texture, const glm::mat3& textureTransform, const engine::TextureWrapParameters& wrapParams) override;
    void drawSpriteBatch(engine::InternalSpriteBatch raw, engine::InternalTexture rawTexture, engine::u32 count) override;

    void drawFilledCircle(engine::u32 segments) override;
    void drawOutlineCircle(engine::u32 segments) override;

    engine::InternalLineMesh lineMeshCreate(const std::vector<engine::Point>& points, engine::LineMode mode) override;
    void lineMeshDestroy(engine::InternalLineMesh mesh) override;
    void drawLineMesh(engine::InternalLineMesh mesh) override;

    // void drawLines(const std::vector<engine::Point>& points, engine::LineMode mode) override;

public:
    static SDLGPUGraphics* create(SDL_Window* window, GraphicsLibrary library);

private:
    bool init();

    bool setupPipelines();

    // MESH & GEOMETRY HELPERS //

    OutlineMeshBuffers createOutlineCircleBuffers(engine::u32 segments);
    OutlineMeshBuffers getOrCreateOutlineCircleBuffers(engine::u32 segments);
    SDL_GPUBuffer* getOrCreateFilledCircleBuffer(engine::u32 segments);
    OutlineMeshBuffers createOutlineBuffersFromPoints(const std::vector<engine::Point>& points, bool looped);

    // DRAW HELPERS //

    void draw(engine::u32 vertices) { SDL_DrawGPUPrimitives(renderPass_, vertices, 1, 0, 0); }
    void draw(engine::u32 vertices, engine::u32 firstVertex) {
        SDL_DrawGPUPrimitives(renderPass_, vertices, 1, firstVertex, 0);
    }

    void drawIndexed(engine::u32 indices) { SDL_DrawGPUIndexedPrimitives(renderPass_, indices, 1, 0, 0, 0); }
    void drawIndexed(engine::u32 vertices, engine::u32 firstVertex, engine::u32 vertexOffset) {
        SDL_DrawGPUIndexedPrimitives(renderPass_, vertices, 1, firstVertex, vertexOffset, 0);
    }

    // SETTERS //

    void setPipeline(SDL_GPUGraphicsPipeline* pipeline) { SDL_BindGPUGraphicsPipeline(renderPass_, pipeline); }

    void setIndexBuffer(SDL_GPUBuffer* indexBuffer) {
        SDL_GPUBufferBinding indexBinding{};
        indexBinding.buffer = indexBuffer;

        SDL_BindGPUIndexBuffer(renderPass_, &indexBinding, SDL_GPU_INDEXELEMENTSIZE_32BIT);
    }

    void setVertexBuffer(SDL_GPUBuffer* vertexBuffer) {
        SDL_GPUBufferBinding vertexBinding{};
        vertexBinding.buffer = vertexBuffer;

        SDL_BindGPUVertexBuffers(renderPass_, 0, &vertexBinding, 1);
    }

    void setFragmentSampler(SDL_GPUTexture* texture, SDL_GPUSampler* sampler) {
        SDL_GPUTextureSamplerBinding textureBinding{};
        textureBinding.texture = texture;
        textureBinding.sampler = sampler;

        if (!textureBinding.sampler)
            return;

        SDL_BindGPUFragmentSamplers(renderPass_, 0, &textureBinding, 1);
    }

    template<class T>
    void pushUniform(engine::u32 slotIndex, const T& v) {
        SDL_PushGPUVertexUniformData(commandBuffer_, slotIndex, &v, sizeof(T));
    }
    
    template<class T>
    void pushUniform(engine::u32 slotIndex, const T& v, engine::u32 size) {
        SDL_PushGPUVertexUniformData(commandBuffer_, slotIndex, &v, size);
    }

    template<class T>
    void pushUniformToCommand(DrawCommand& command, engine::u32 slot, const T& ubo) {
        static_assert(sizeof(T) <= sizeof(DrawCommand::uniforms), "UBO too big for DrawCommand");
        static_assert(std::is_trivially_copyable_v<T>);
        command.uniformSlot = slot;
        command.uniformSize = sizeof(T);
        std::memcpy(command.uniforms, &ubo, sizeof(T));
    }

private:
    GraphicsLibrary graphicsLibrary_;

    engine::u32 numTexturesAllocated_ = 0;

    SDL_Window* window_ = nullptr;
    SDL_GPUDevice* device_ = nullptr;

    std::vector<DrawCommand> drawCommands_ = {};

    SDL_GPUBuffer* quadVertexBuffer_ = nullptr;

    // DRAW PASS VARIABLES //
    SDL_GPUCommandBuffer* commandBuffer_ = nullptr;
    SDL_GPURenderPass* renderPass_ = nullptr;

    // PIPELINES //
    Pipelines defaultSpritePipeline_;
    Pipelines spriteBatchPipeline_;
    Pipelines circlePipeline_;
    Pipelines outlinePipeline_;
    Pipelines solidMeshPipeline_;
    Pipelines textureMeshPipeline_;

    // CACHE //
    std::unordered_map<engine::u32, SDL_GPUBuffer*>  circleBuffers_ = {}; // segment count, buffer
    std::unordered_map<engine::u32, OutlineMeshBuffers>  outlineCircleBuffers_ = {}; // segment count, buffers

    // GLOBAL STATE //
    engine::BlendMode activeBlendMode_ = engine::BlendMode::Normal;
    glm::mat4 activeTransform_ = {};
    engine::Color4F activeDrawColor_ = {};
    engine::u32 activeLineWidth_ = 1;
};

}