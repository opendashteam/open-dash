#pragma once

#include "types.h"
#include "SpriteFrame.h"

namespace opendash::engine
{

using InternalSpriteBatch = void*;

class SpriteBatch
{
private:
    inline SpriteBatch() {}

public:
    ~SpriteBatch();

    inline u32 getSize() const { return size_; }
    inline u32 getCapacity() const { return capacity_; }

    void resize(u32 newSize);

    void setSprite(
        u32 index,
        const glm::mat3& textureTransform
    );

    void setSpriteFrame(u32 index, SpriteFrame* spriteFrame);
    void setSpriteFrame(u32 index, SpriteFrame* spriteFrame, const glm::vec2& position);

    void draw(Texture* texture);

    static std::unique_ptr<SpriteBatch> create();

private:
    InternalSpriteBatch internal_;
    u32 size_ = 0;
    u32 capacity_ = 0;
};

};