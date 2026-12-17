#pragma once

#include "ColorNode.h"
#include "../rendering/LineMesh.h"

namespace opendash::constants {
    constexpr int LightningDefaultDisplacement = 160;
    constexpr int LightningDefaultMinDisplacement = 8;
    constexpr float LightningDefaultDuration = 0.5f; // seconds
}

namespace opendash::engine
{

struct LightningPreset {
    u32 lineWidth;
    Color3B color;
    int displacement;
};

class Lightning : public ColorNode {
public:
    Lightning() = default;
    static std::unique_ptr<Lightning> create(const Point& strikePoint, const Point& secondStrikePoint = PointZero, float duration = constants::LightningDefaultDuration);

    /*
        Open Dash addition.
    */
    static std::unique_ptr<Lightning> createWithPreset(const Point& strikePoint, const LightningPreset& preset, const Point& secondStrikePoint = PointZero);

    // setters
    void setLineWidth(u32 lineWidth) { lineWidth_ = lineWidth; }

    // getters
    u64 getSeed() const { return seed_; }
    u32 getLineWidth() const { return lineWidth_; }
    bool isSplitMode() const { return splitMode_; }

private:
    bool init(const Point& strikePoint, const Point& secondStrikePoint, float duration);
    bool initWithPreset(const Point& strikePoint, const LightningPreset& preset, const Point& secondStrikePoint = PointZero);
    void strike();
    void draw() override;
private:

    Point strikePoint_;
    Point secondStrikePoint_;

    u64 seed_ = rand();
    u32 lineWidth_ = 2;

    bool splitMode_ = false;
    bool removeAfterFinish_ = true;

    int displacement_ = constants::LightningDefaultDisplacement;
    int minDisplacement_ = constants::LightningDefaultMinDisplacement;

    float duration_ = constants::LightningDefaultDuration;

    LineMesh line_ = LineMesh(LineMode::List);
};

}