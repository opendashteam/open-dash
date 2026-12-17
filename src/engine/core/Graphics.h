#pragma once

#include "types.h"
#include "../Texture.h"
#include "SpriteBatch.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Mesh.h"
#include "../rendering/LineMesh.h"

namespace opendash::engine
{

class LineMesh;

// Abstract class
class Graphics
{
public:
    enum class TextureFormat {
        RGB_UBYTE,
        RGBA_UBYTE
    };
    
    virtual bool beginDraw() = 0;
    virtual void finishDraw() = 0;

    // GLOBAL STATE //
    virtual void setBlendMode(const BlendMode& blendMode) = 0;
    virtual void setTransform(const glm::mat4& transform) = 0;
    virtual void setDrawColor(const Color4F& drawColor) = 0;
    virtual void setLineWidth(engine::u32 lineWidth) = 0;

    // Should only be called between beginDraw() and finishDraw()
    virtual void setViewProjectionMatrix(const glm::mat4& viewProjection) = 0;

    virtual InternalTexture textureCreate(u32 width, u32 height, TextureFormat format, void* data) = 0;
    virtual void textureDestroy(InternalTexture texture) = 0;

    // SPRITE BATCH //
    virtual InternalSpriteBatch spriteBatchCreate() = 0;
    virtual void spriteBatchResize(InternalSpriteBatch batch, u32 spriteCount) = 0;
    virtual void spriteBatchSetSprite(InternalSpriteBatch batch, u32 spriteIndex, const glm::mat3& textureTransform) = 0;
    virtual void spriteBatchDestroy(InternalSpriteBatch batch) = 0;
    virtual void drawSpriteBatch(InternalSpriteBatch raw, InternalTexture rawTexture, u32 count) = 0;

    // MESH //
    virtual InternalMesh meshCreate() = 0;
    virtual void meshResize(InternalMesh mesh, u32 vertexCount) = 0;
    virtual MeshVertex* meshGetBuffer(InternalMesh mesh) = 0;
    virtual void meshFlushBufferRange(InternalMesh mesh, u32 firstVertex, u32 vertexCount) = 0;
    virtual void meshDestroy(InternalMesh mesh) = 0;
    virtual void drawMesh(InternalMesh mesh, InternalTexture rawTexture, u32 vertexCount) = 0;

    virtual void drawSprite(InternalTexture texture, const glm::mat3& textureTransform, const engine::TextureWrapParameters& wrapParams) = 0;

    inline void drawSprite(Texture* texture, const glm::mat3& textureTransform, const engine::TextureWrapParameters& wrapParams) {
        drawSprite(texture->getInternalObject(), textureTransform, wrapParams);
    }

    virtual void drawFilledCircle(engine::u32 segments) = 0;
    virtual void drawOutlineCircle(engine::u32 segments) = 0;

    virtual InternalLineMesh lineMeshCreate(const std::vector<Point>& points, LineMode mode) = 0;
    virtual void lineMeshDestroy(InternalLineMesh mesh) = 0;
    virtual void drawLineMesh(InternalLineMesh mesh) = 0;

    // virtual void drawLines(const std::vector<Point>& points, LineMode mode) = 0;

public:
    static Graphics* get();
};

};