#pragma once

#include <SDL3/SDL.h>
#include "engine/core/types.h"
#include "../Window.h"

namespace opendash::engine::platform {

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

};