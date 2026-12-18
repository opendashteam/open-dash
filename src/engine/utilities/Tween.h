#pragma once

#include "../core/types.h"
#include <vector>
#include "../core/Director.h"
#include "MathUtils.h"
#include "../core/types.h"

namespace opendash::engine
{

template <typename T = float>
struct TweenOptions {
    EasingType easing = EasingType::Linear;
    Callback<T> onUpdate = nullptr;
    Callback<> onComplete = nullptr;
    bool yoyo = false;
};

template <typename T = float>
struct TweenKeyframe {
    float duration;
    T to;
    std::function<float(float)> easeFunction;
    TweenOptions<T> options;
};

class TweenBase {
    friend class Director;
public:
    virtual ~TweenBase() = default;
    /*
        Stops a tween from deleting itself upon completion.
    */
    TweenBase& retain();

    /*
        Sets the repeat count to infinity. The tween will loop until stopped by `stopRepeating()`.
        This overrides `setRepeatCount()` if called after it.
        This is a no-op when duration is 0.
    */
    TweenBase& repeatForever();

    /*
        Cancels looping entirely.
    */
    TweenBase& stopRepeating();

    void start();
    void pause();
    void resume();

    /*
        Stops the tween from running and resets progress.
    */
	void stop();

    /*
        Resets the tween's progress to the beginning, starts it again if it was running.
    */
    virtual void restart() = 0;
    
protected:
    virtual void step(float dt) = 0;
    void tweenCompleted();

    int keyframeIndex_ = 0;

    float elapsed_ = 0.0f;

    bool paused_ = false;
    bool running_ = false;
    bool deleteSelf_ = true;
    bool reversed_ = false;
    bool repeatForever_ = false;
    bool hasEverStarted_ = false;
};

// STORING A TWEEN AS A CLASS MEMBER //
/*
    Store as a pointer. Example:
    tween_ = &Tween<float>::create(0.0f);

    Configure:
    tween_->to(...).delay(...).call(...)
*/

template <typename T>
class Tween : public TweenBase {
public:
    static Tween& create(T initialValue) {
        std::unique_ptr<Tween> t = std::make_unique<Tween<T>>();
        t->initialValue_ = initialValue;
        t->from_ = initialValue;
        t->value_ = initialValue;
        TweenBase& base = Director::get()->queueTween(std::move(t));

        return static_cast<Tween&>(base);
    }

    void restart() override {
        keyframeIndex_ = 0;
        value_ = initialValue_;
        from_ = initialValue_;
        reversed_ = false;
        elapsed_ = 0.0f;
        if (running_) start();
    }

    void addKeyframe(const TweenKeyframe<T>& keyframe) {
        keyframes_.push_back(keyframe);
    }

    void step(float dt) override {
        if (!running_ || paused_ || keyframes_.size() <= 0) return;

        elapsed_ += dt;
        auto& kf = keyframes_[keyframeIndex_];

        if (kf.duration <= 0.0f) { // Prevent division by zero
            value_ = kf.to;
        }
        else {
            auto& easeFn = kf.easeFunction;
            float t = std::clamp(elapsed_ / kf.duration, 0.0f, 1.0f);

            if (reversed_) t = 1.0f - t;

            float easedT = easeFn ? easeFn(t) : t;
      
            value_ = lerp(from_, kf.to, easedT);
        }

        if (auto& onUpdate = kf.options.onUpdate)
            onUpdate(value_);

        if (kf.duration <= 0.0f) {
            keyframeCompleted(kf);
            return;
        }

        if (elapsed_ >= kf.duration) {
            if (kf.options.yoyo && !reversed_) {
                reverseFromYoyo(kf);
                return;
            }

            else keyframeCompleted(kf);
        }
    }

    void keyframeCompleted(const TweenKeyframe<T>& kf) {
        if (auto& onComplete = kf.options.onComplete)
            onComplete();

        from_ = kf.to;
        elapsed_ -= kf.duration;
        keyframeIndex_++;
        reversed_ = false;

        if (keyframeIndex_ >= keyframes_.size())
            tweenCompleted();
    }

    void reverseFromYoyo(const TweenKeyframe<T>& kf) {
        reversed_ = true;
        elapsed_ -= kf.duration;
    }

    Tween& delay(float seconds) {
        addKeyframe({
            .duration = seconds,
            .to = value_,
            .easeFunction = nullptr,
            .options = {}
        });
        return *this;
    }

    /*
        Note: onComplete on a keyframe runs the SAME frame that keyframe is done, while
        a `.call()` chained will wait for a new frame to be called. Do not expect
        onComplete and .call() to behave the same for single-keyframed tweens, they
        execute a frame apart.
    */
    Tween& to(float duration, T to, const TweenOptions<T> &options) {
        addKeyframe({
            .duration = duration,
            .to = to,
            .easeFunction = getEasingFunction(options.easing),
            .options = options
        });
        return *this;
    }

    Tween& to(float duration, T to, Callback<T> onUpdate) {
        addKeyframe({
            .duration = duration,
            .to = to,
            .options = {
                .onUpdate = onUpdate
            }
        });
        return *this;
    }

    Tween& to(float duration, T to, Callback<T> onUpdate, Callback<> onComplete) {
        addKeyframe({
            .duration = duration,
            .to = to,
            .options = {
                .onUpdate = onUpdate,
                .onComplete = onComplete
            }
        });
        return *this;
    }
    
    /*
        Chain a callback.
    */
    Tween& call(Callback<> call) {
        addKeyframe({
            .duration = 0.0f,
            .to = value_,
            .easeFunction = nullptr,
            .options = {
                .onComplete = call
            }
        });
        return *this;
    }

protected:
    T value_{};
    T initialValue_{};
    T from_{};
    std::vector<TweenKeyframe<T>> keyframes_ = {};
};

}