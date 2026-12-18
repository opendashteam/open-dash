#include "PlayerFireBoostSprite.h"

namespace opendash
{

using namespace engine;

bool PlayerFireBoostSprite::init() {

    if (!Sprite::initWithPath("fireBoost_001-uhd.png")) {
        return false;
    }

    setAnchorPoint(0.5f, 1.0f);
    return true;
}

void PlayerFireBoostSprite::loopFireAnimation() {

    if (!tween_) {
        
        Size s1 = { size_ * 1.2f, size_ };
        Size s2 = { size_ * 0.6f, size_ * 1.5f };

        auto onUpdate = [this](const Size& s){ setScale(s); };

        tween_ = &Tween<Size>::create(getScale());
        tween_->to(0.06f, s1, onUpdate)
               .to(0.06f, s2, onUpdate)
               .repeatForever()
               .retain()
               .start();        
    }
    else tween_->restart();

}

void PlayerFireBoostSprite::animateFireIn() {

    if (tween_) tween_->stop();

    Size size = { size_ * 0.6f, size_ * 1.5f };

    Tween<Size>::create(getScale())
        .to(0.06f, size, {
            .onUpdate = [this](const Size& s) { setScale(s); },
            .onComplete = [this]{
                loopFireAnimation();
            }
        })
        .start();

}

void PlayerFireBoostSprite::animateFireOut() {

    if (tween_) tween_->stop();

    Size endSize = { 0.01f, 0.01f };
    auto onUpdate = [this](const Size& s){ setScale(s); };
    
    Tween<Size>::create(getScale())
        .to(0.4f, endSize, {
            .onUpdate = onUpdate,
            .onComplete = [this]{
                loopFireAnimation();
            }
        })
        .start();
}

}