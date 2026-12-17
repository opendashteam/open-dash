#pragma once

#include <SDL3/SDL.h>
#include "engine/core/types.h"
#include "../Window.h"

namespace opendash::platform {

#define std140_vec2 alignas(8)  glm::vec2
#define std140_vec3 alignas(16) glm::vec3
#define std140_vec4 alignas(16) glm::vec4
#define std140_mat2 alignas(8)  glm::mat2
#define std140_mat3 alignas(16) glm::mat3x4
#define std140_mat4 alignas(16) glm::mat4
#define std140_bool alignas(4) bool

struct DrawCommand {
    SDL_GPUGraphicsPipeline* pipeline;

    engine::u32 uniformSlot;
    engine::u32 uniformSize;
    alignas(16) engine::u8 uniforms[128];

    SDL_GPUBuffer* vertexBuffer;
    SDL_GPUBuffer* indexBuffer = nullptr; // optional
    SDL_GPUTexture* texture = nullptr; // for textures only
    SDL_GPUSampler* sampler = nullptr;

    engine::u32 count; // vertices or indices
    engine::u32 first = 0; // first vertex/index
    engine::i32 vertexOffset = 0;
};

// Alias enums because the SDL_GPU ones are ridiculously long
enum class VertexFormat {
    Float  = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT,
    Float2 = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2,
    Float3 = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3,
    Float4 = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4,
    // 4 unsigned bytes with each value normalized [0, 255] => [0.0, 1.0]
    UByte4_Norm = SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4_NORM
};

enum class Primitive {
    TriangleList  = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST,
    TriangleStrip = SDL_GPU_PRIMITIVETYPE_TRIANGLESTRIP
};

struct VertexAttribute {
    engine::u32 location;
    VertexFormat type;
};

struct PipelineOptions {
    Primitive primitive;
    std::vector<VertexAttribute> attributes;
    SDL_GPUShader* vertexShader;
    SDL_GPUShader* fragmentShader;
    bool includeMultiplicative = false;
};

struct Pipelines {
    SDL_GPUGraphicsPipeline* normal = nullptr;
    SDL_GPUGraphicsPipeline* additive = nullptr;
    SDL_GPUGraphicsPipeline* multiplicative = nullptr;

    SDL_GPUGraphicsPipeline* get(const engine::BlendMode& blendMode) {
        switch (blendMode) {
            default:
            case engine::BlendMode::Normal: return normal;
            case engine::BlendMode::Additive: return additive;
            case engine::BlendMode::Multiplicative: return multiplicative;
        }
    }
};

static const float quadVerticies[] = {
    0.0f, 0.0f,
    0.0f, 1.0f,
    1.0f, 0.0f,
    1.0f, 1.0f
};

struct SpriteQuadVertex {
    glm::vec2 position;
    glm::vec2 texCoord;
    glm::vec4 color;
};

using SpriteQuadVertexSet = SpriteQuadVertex[4];
using SpriteQuadIndexSet  = engine::u32[6];

enum class SpriteBatchDirtyType { None, Set, Range };

#define DIRTY_SPRITE_SET_MAX_SIZE 8

struct SpriteBatchContainer {
    engine::u32 capacity = 0;
    SpriteQuadVertexSet* vertexBufferMapped = nullptr;
    SDL_GPUTransferBuffer* vertexUploadBuffer = nullptr;
    SDL_GPUBuffer* vertexBuffer = nullptr;
    SDL_GPUBuffer* indexBuffer = nullptr;

    SpriteBatchDirtyType dirtyType = SpriteBatchDirtyType::None;
    std::set<engine::u32> dirtySpriteSet;
    engine::u32 dirtySpriteRangeStart;
    engine::u32 dirtySpriteRangeEnd;
};

struct TextureContainer {
    SDL_GPUTexture* texture;
    engine::u32 width, height;
};

struct MeshContainer {
    SDL_GPUTransferBuffer* uploadBuffer = nullptr;
    SDL_GPUBuffer* vertexBuffer = nullptr;
    void* mappedData = nullptr;
    engine::u32 vertexCapacity = 0;
};

struct MeshUBO {
    std140_mat4 positionTransform;
    std140_vec4 color;
};

static engine::TextureWrapParameters spriteBatchWrapParams = {
    engine::WrapMode::Clamp,
    engine::WrapMode::Clamp
};

struct SpriteBatchPropertiesUBO {
    std140_mat4 positionTransform;
    std140_vec4 globalColor;
};

struct OutlineUBO {
    std140_mat4 positionTransform;
    std140_vec4 color;
    float lineWidth;
};

struct SpritePropertiesUBO {
    std140_mat4 positionTransform;
    std140_mat3 textureTransform;
    std140_vec4 color;
};

struct OutlineMeshBuffers {
    SDL_GPUBuffer* vertexBuffer;
    SDL_GPUBuffer* indexBuffer;
    engine::u32 indexCount;
};

};