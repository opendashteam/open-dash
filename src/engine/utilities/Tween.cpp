#include "Tween.h"

namespace opendash::engine
{

TweenBase& TweenBase::retain() {
    deleteSelf_ = false;
    return *this;
}

TweenBase &TweenBase::repeatForever() {
    repeatForever_ = true;
    return *this;
}

TweenBase &TweenBase::stopRepeating() {
    repeatForever_ = false;
    return *this;
}

void TweenBase::start() {
    if (running_) return;
    restart();
    running_ = true;

    if (!hasEverStarted_) {
        hasEverStarted_ = true;
        Director::get()->startTween(this);
    }
}

void TweenBase::stop() {
    running_ = false;
    restart();
}

void TweenBase::pause() {
    paused_ = true;
}

void TweenBase::resume() {
    paused_ = false;
}

void TweenBase::tweenCompleted() {
    if (repeatForever_) {

        // Resetting elapsed time during loops causes drift
        float elapsed = elapsed_;
        restart();
        elapsed_ = elapsed;

        return;
    }

    running_ = false;

    if (deleteSelf_)
        Director::get()->removeTween(this);
}

}