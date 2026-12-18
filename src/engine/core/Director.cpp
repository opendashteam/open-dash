#include "Director.h"
#include "../../platform/Window.h"
#include "../AssetManager.h"
#include <SDL3/SDL.h>
#include "../utilities/MathUtils.h"

namespace opendash::engine
{

void Director::start() {
    lastTime_ = getTime();
}

void Director::end() {
    platform::Window::setInputScheduler(nullptr);

    AssetManager::get()->releaseAllTextures();
    AssetManager::get()->releaseAllFonts();
}

void Director::computeDeltaTime() {
    double now = getTime();
    deltaTime_ = now - lastTime_;
    lastTime_ = now;
    scaledDeltaTime_ = deltaTime_ * timeScale_;
}

void Director::updateLayouts() {
    if (!runningScene_) {
        areLayoutsDirty_ = false;
        return;
    }

    runningScene_->traversePostorder([](Node* node) {
        if (node && node->getLayout())
            node->getLayout()->calculateMinSizeProjected();
    });

    runningScene_->layout();
    areLayoutsDirty_ = false;
}

void Director::tick() {
    computeDeltaTime();
    
    totalTime_ += deltaTime_;
    scaledTotalTime_ += scaledDeltaTime_;
    frames_++;

    accumulatedFrames_++;
    accumulatedDeltaTime_ += deltaTime_;
    worstDeltaTime_ = std::max(worstDeltaTime_, deltaTime_);

    if (accumulatedFrames_ == kDirectorFramerateAverageInterval) {
        averageFramerate_ = accumulatedFrames_ / accumulatedDeltaTime_;
        worstFrameTime_ = worstDeltaTime_ * 1000.0;

        accumulatedFrames_ = 0;
        accumulatedDeltaTime_ = 0.0f;
        worstDeltaTime_ = 0.0f;
    }

    handleTweens();
    handleScheduledCallbacks();

    Graphics* gfx = platform::Window::getGraphics();

    if (!gfx->beginDraw()) return;

    // projectionMatrix_ = glm::ortho(0.0f, windowSize.width, 0.0f, windowSize.height, -1.0f, 1.0f);

    gfx->setViewProjectionMatrix(getProjectionMatrix());
    
    runningScene_->update(scaledDeltaTime_);

    if (areLayoutsDirty_)
        updateLayouts();

    runningScene_->render();

    gfx->finishDraw();
}

void Director::setScene(std::unique_ptr<Scene> &scene) {
    runningScene_ = std::move(scene);
}

void Director::setContentScaleFactor(float contentScaleFactor) {
    if (contentScaleFactor <= 0.0f)
        return;
    contentScaleFactor_ = contentScaleFactor;
    invertedContentScaleFactor_ = 1.0f / contentScaleFactor;
}

void Director::setDesignResolutionSize(const Size &designResolutionSize) {
    designResolutionSize_ = designResolutionSize;
    updateScreenScale();
}

void Director::setTimeScale(float timeScale) {
    timeScale_ = timeScale;
}

void Director::updateCameraViewProjection() {
    projectionMatrix_ = glm::ortho(
        cameraPosition_.x, cameraPosition_.x + visibleSize_.width,
        cameraPosition_.y, cameraPosition_.y + visibleSize_.height,
        -1.0f, 1.0f
    );
    inverseProjectionMatrix_ = glm::inverse(projectionMatrix_);
}

void Director::setCameraPosition(const Point &cameraPosition) {
    if (cameraPosition.x == cameraPosition_.x && cameraPosition.y == cameraPosition_.y)
        return;

    cameraPosition_ = cameraPosition;

    if (runningScene_) {
        runningScene_->onCameraMoved();
    }

    updateCameraViewProjection();
}

void Director::setCameraPosition(float x, float y) {
    setCameraPosition({x, y});
}

void Director::setCameraPositionX(float cameraPositionX) {
    setCameraPosition({cameraPositionX, cameraPosition_.y});
}

void Director::setCameraPositionY(float cameraPositionY) {
    setCameraPosition({cameraPosition_.x, cameraPositionY});
}

void Director::moveCameraBy(float deltaX, float deltaY) {
    setCameraPosition({cameraPosition_.x + deltaX, cameraPosition_.y + deltaY});
}

void Director::moveCameraByX(float deltaX) {
    setCameraPosition({cameraPosition_.x + deltaX, cameraPosition_.y});
}

void Director::moveCameraByY(float deltaY) {
    setCameraPosition({cameraPosition_.x, cameraPosition_.y + deltaY});
}

glm::mat4 Director::getProjectionMatrix() const {
    return projectionMatrix_;
}

Scene* Director::getRunningScene() const {
    return runningScene_.get();
}

const Size &Director::getDesignResolutionSize() const {
    return designResolutionSize_;
}

double Director::getTime() const {
    return platform::Window::getTime();
}

double Director::getLastTime() const {
    return lastTime_;
}

float Director::getDeltaTime() const {
    return deltaTime_;
}

float Director::getScreenScale() const {
    return screenScale_;
}

float Director::getScreenScaleFactorMax() const {
    return screenScaleFactorMax_;
}

float Director::getTimeScale() const {
    return timeScale_;
}

float Director::getScaledDeltaTime() const {
    return scaledDeltaTime_;
}

float Director::getTotalTime() const {
    return totalTime_;
}

float Director::getScaledTotalTime() const {
    return scaledTotalTime_;
}

u32 Director::getTotalFrames() const {
    return frames_;
}

float Director::getFrameTime() const {
    return deltaTime_ * 1000.0;
}

float Director::getWorstFrameTime() const {
    return worstFrameTime_;
}

float Director::getAverageFrameRate() const {
    return averageFramerate_;
}

float Director::getRawFrameRate() const {
    return deltaTime_ <= 0 ? 0 : 1.0 / deltaTime_;
}

const Point &Director::getCameraPosition() const { return cameraPosition_; }
float Director::getCameraPositionX() const { return cameraPosition_.x; }
float Director::getCameraPositionY() const { return cameraPosition_.y; }

void Director::setUseCameraIndependentProjection(Graphics *gfx, bool cameraIndependent) {
    if (cameraIndependent == useIndependantCameraProjection_)
        return;

    useIndependantCameraProjection_ = cameraIndependent;

    gfx->setViewProjectionMatrix(
        cameraIndependent
            ? projectionMatrixCameraIndependent_
            : projectionMatrix_
    );
}

const Size& Director::getVisibleSize() const {
    return visibleSize_;
}

const Size &Director::getFrameSize() const {
    return frameSize_;
}

void Director::handleTweens() {
    for (TweenBase* tween : activeTweens_) {
        if (tween) tween->step(scaledDeltaTime_);
    }

    for (TweenBase* target : pendingTweenRemovals_) {
        std::erase_if(activeTweens_, [target](TweenBase* t) {
            return t == target;
        });

        std::erase_if(allTweens_, [target](const std::unique_ptr<TweenBase>& t) {
            return t.get() == target;
        });
    }

    pendingTweenRemovals_.clear();
}

TweenBase& Director::queueTween(std::unique_ptr<TweenBase> tween) {
    allTweens_.push_back(std::move(tween));
    return *allTweens_.back();
}

void Director::startTween(TweenBase *tween) {
    activeTweens_.push_back(tween);
}

void Director::removeTween(TweenBase *tween) {
    // Queue instead of deleting immediately
    pendingTweenRemovals_.push_back(tween);
}

void Director::scheduleNextFrame(Callback<> callback) {
    scheduleOnce(callback, 0.0f);
    // Using a delay of zero means it will be automatically picked up
    // the next iteration of Director::tick, since this function can't be called
    // before scheduled callbacks are handled.
}

// WARNING: You will run into bugs if you schedule from inside another callback.
// Use tweens until a better solution exists
void Director::scheduleOnce(Callback<> callback, float delaySeconds) {
    if (!callback) return;

    scheduledCallbacks_.push_back({callback, delaySeconds});
}

void Director::handleScheduledCallbacks() {
    for (auto& callback : scheduledCallbacks_) {
        callback.delayRemaining -= scaledDeltaTime_;
        if (callback.delayRemaining <= 0.0f)
            callback.function();
    }

    std::erase_if(scheduledCallbacks_, [](const ScheduledCallback& callback) {
        return callback.delayRemaining <= 0.0f;
    });
}

Point Director::toWorldPosition(const Point& screenPos) const {
    glm::vec4 ndc = {
        screenPos.x / frameSize_.width * 2.0f - 1.0f,
        1.0 - screenPos.y / frameSize_.height * 2.0f,
        0.0f,
        1.0f
    };
    glm::vec4 ret = inverseProjectionMatrix_ * ndc;
    return {ret.x, ret.y};
}

Point Director::toScreenPosition(const Point& worldPos) const {
    glm::vec4 ndc = projectionMatrix_ * glm::vec4(worldPos.toGLM(), 0, 1);
    return Point(
        (ndc.x + 1.0f) / 2.0f * frameSize_.width,
        (1.0f - ndc.y) / 2.0f * frameSize_.height
    );
}

bool Director::init() {
    platform::Window::setInputScheduler(&inputScheduler_);

    return true;
}

void Director::setVisibleSize(const Size &visibleSize) {
    visibleSize_ = visibleSize;
}

void Director::setFrameSize(const Size &frameSize) {
    frameSize_ = frameSize;
}

void Director::updateScreenScale()
{
    if (frameSize_.width <= 0.0f || frameSize_.height <= 0.0f) return;
    if (designResolutionSize_.width <= 0.0f || designResolutionSize_.height <= 0.0f) return;

    const Size& design = designResolutionSize_;
    const float scaleX = frameSize_.width  / design.width;
    const float scaleY = frameSize_.height / design.height;

    if (scaleY <= scaleX) { // ResolutionPolicy Fixed Height
        screenScale_ = scaleY;
        visibleSize_ = { frameSize_.width / scaleY, design.height };
    }
    else { // ResolutionPolicy Fixed Width
        screenScale_ = scaleX;
        visibleSize_ = { design.width, frameSize_.height / scaleX };
    }

    screenScaleFactorW_ = visibleSize_.width  / design.width;
    screenScaleFactorH_ = visibleSize_.height / design.height;
    screenScaleFactor_    = std::min(screenScaleFactorW_, screenScaleFactorH_);
    screenScaleFactorMax_ = std::max(screenScaleFactorW_, screenScaleFactorH_);

    updateCameraViewProjection();

    projectionMatrixCameraIndependent_ = glm::ortho(
        0.0f, visibleSize_.width,
        0.0f, visibleSize_.height,
        -1.0f, 1.0f
    );
    inverseProjectionMatrixCameraIndependent_ = glm::inverse(projectionMatrixCameraIndependent_);
}

void Director::onWindowResized(const Size &frameSize)
{
    if (frameSize.width <= 0.0f || frameSize.height <= 0.0f)
        return; // minimized
    if (frameSize.width == frameSize_.width && frameSize.height == frameSize_.height)
        return;

    setFrameSize(frameSize);
    updateScreenScale();

    if (runningScene_)
        runningScene_->onViewResized();
}

}