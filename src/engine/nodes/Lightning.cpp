#include "Lightning.h"
#include "../utilities/Tween.h"

namespace opendash::engine
{

unsigned int getNextRandom(u64* seed)
{
    (*seed) = (*seed) * 1103515245 + 12345;
    return (unsigned)((*seed) / 65536) % 32768;
}

Point generateLightning(const Point& from, const Point& to, int d, int minD, u64 seed, std::vector<Point>& points)
{
    Point midPoint = (from + to) / 2;

    if (d < minD) {
        points.push_back(from);
        points.push_back(to);   
    }
    else {
        midPoint.x += ((getNextRandom(&seed) % 101) / 100.0f - 0.5f) * d;
        midPoint.y += ((getNextRandom(&seed) % 101) / 100.0f - 0.5f) * d;

        generateLightning(from, midPoint, d / 2, minD, seed, points);
        generateLightning(to, midPoint, d / 2, minD, seed, points);        
    }
    
    return midPoint; // returns the initial mid point
}

std::vector<Point> computeLightningPoints(const Point& strikePoint, const Point& secondStrikePoint, int displacement, int minDisplacement, u64 seed, bool split) {
    std::vector<Point> points = {};

    Point midPoint = generateLightning(PointZero, strikePoint, displacement, minDisplacement, seed, points);

    if (split) {
        generateLightning(midPoint, secondStrikePoint, displacement / 2, minDisplacement, seed, points);
    }

    return points;
}

std::unique_ptr<Lightning> Lightning::create(const Point &from, const Point& to, float duration)
{
    auto ret = std::make_unique<Lightning>();

    if (ret->init(from, to, duration)) {
        return ret;
    }

    return nullptr;
}

std::unique_ptr<Lightning> Lightning::createWithPreset(const Point &strikePoint, const LightningPreset &preset, const Point &secondStrikePoint)
{
    auto ret = std::make_unique<Lightning>();

    if (ret->initWithPreset(strikePoint, preset)) {
        return ret;
    }

    return nullptr;
}

bool Lightning::initWithPreset(const Point &strikePoint, const LightningPreset &preset, const Point &secondStrikePoint)
{
    setColor(preset.color);
    lineWidth_ = preset.lineWidth;
    displacement_ = preset.displacement;
    
    return init(strikePoint, secondStrikePoint, constants::LightningDefaultDuration);
}

bool Lightning::init(const Point &strikePoint, const Point &secondStrikePoint, float duration) {

    strikePoint_ = strikePoint;
    secondStrikePoint_ = secondStrikePoint;
    duration_ = duration;
    line_.setPoints(
        computeLightningPoints(strikePoint_, secondStrikePoint_, displacement_,minDisplacement_, seed_, splitMode_)
    );

    strike();  

    return true;
}

void Lightning::strike() {

    Tween<float>::create(getOpacity())
        .to(duration_, 0.0f, {
            .onUpdate = [this](float v){ setOpacity(v); },
            .onComplete = [this] {
                if (removeAfterFinish_) removeFromParentAndCleanup();
            }
        })
        .start();

}

void Lightning::draw() {

    Graphics* gfx = Graphics::get();

    gfx->setTransform(getWorldTransform());
    gfx->setDrawColor(getRenderColor());
    gfx->setLineWidth(lineWidth_);
    gfx->setBlendMode(BlendMode::Additive);

    line_.draw();
}

}