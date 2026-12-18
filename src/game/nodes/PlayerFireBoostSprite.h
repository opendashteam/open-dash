#pragma once
#include "../engine.h"

namespace opendash
{

class PlayerFireBoostSprite : public engine::Sprite {
public:
    CREATE_FUNC(PlayerFireBoostSprite)
    void loopFireAnimation();
    void animateFireIn();
    void animateFireOut();
    void setSize(float size) { size_ = size; }
    float getSize() const { return size_; }

protected:
    bool init() override;
private:
    float size_ = 1.0f;
    engine::Tween<engine::Size>* tween_ = nullptr;
};

}