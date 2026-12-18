#pragma once

#include "../core/types.h"
#include "../core/macros.h"
#include <vector>
namespace opendash::engine
{

inline float deg(float radians) {
    return radians * 57.29577951f; // Match CC_RADIANS_TO_DEGREES
}

inline float rad(float degrees) {
    return degrees * 0.01745329252f; // Match CC_DEGREES_TO_RADIANS
}

inline float randomMinus1And1() { // Match CCRANDOM_MINUS1_1
    return (2.0f * ( (float)rand() / RAND_MAX) ) - 1.0f;
}

template <typename T>
inline T roundTo(T val, u32 decimalPlaces) {
    return std::round(val * decimalPlaces * 10.0) / (10.0 * decimalPlaces);
}

inline float clampAngle(float angle) {
    if (angle > 360.0f)
        return angle - 360.0f;
    if (angle < 0.0f)
        return angle + 360.0f;
    return angle;
}

inline float getPerpendicularAngleCCW(float angle) {
    if (angle > 270.0f)
        return angle - 270.0f;
    else
        return angle + 90.0f;
}

inline std::vector<Point> computeCirclePoints(u32 segments) {
    std::vector<Point> points{};

    const float radiansPerSegment = 2.0f * CC_PI / segments;
    
    for (u32 i = 0; i < segments; i++) {
        u32 idx = (i % 2 == 0)
            ? i / 2
            : segments - 1 - (i - 1) / 2;

        float radians = idx * radiansPerSegment;
        points.push_back({cosf(radians), sinf(radians)});
    }

    return points;
}

inline OutlineMesh computeOutlineCirclePoints(u32 segments) {
    OutlineMesh mesh{};

    const float radiansPerSegment = 2.0f * CC_PI / segments;

    for (u32 i = 0; i < segments; i++) {
        u32 next = (i + 1) % segments;

        float radians = i * radiansPerSegment;
        float nextRadians = next * radiansPerSegment;

        glm::vec2 segStart{cosf(radians), sinf(radians)};
        glm::vec2 segEnd{cosf(nextRadians), sinf(nextRadians)};

        u32 base = static_cast<u32>(mesh.vertices.size());

        // 4 corners: side in {-1, +1}, endpoint in {0, 1}
        mesh.vertices.push_back({segStart, segEnd, -1.0f, 0.0f}); // 0
        mesh.vertices.push_back({segStart, segEnd,  1.0f, 0.0f}); // 1
        mesh.vertices.push_back({segStart, segEnd, -1.0f, 1.0f}); // 2
        mesh.vertices.push_back({segStart, segEnd,  1.0f, 1.0f}); // 3

        // Two triangles covering the quad
        mesh.indices.push_back(base + 0);
        mesh.indices.push_back(base + 1);
        mesh.indices.push_back(base + 2);

        mesh.indices.push_back(base + 2);
        mesh.indices.push_back(base + 1);
        mesh.indices.push_back(base + 3);
    }

    return mesh;
}

inline float slerp2D(float fromAngle, float toAngle, float t)
{
    float halfFrom = fromAngle * 0.5f;
    float halfTo = toAngle   * 0.5f;

    float cosFrom = cosf(halfFrom);
    float sinFrom = sinf(halfFrom);
    float cosTo = cosf(halfTo);
    float sinTo = sinf(halfTo);

    float cosOmega = (sinTo * sinFrom) + (cosTo * cosFrom);

    if (cosOmega < 0.0f)
    {
        cosOmega = -cosOmega;
        sinTo = -sinTo;
        cosTo = -cosTo;
    }

    float coeff0 = 1.0f - t;
    float coeff1 = t;

    if ((1.0f - cosOmega) > 0.0001f)
    {
        float omega    = acosf(cosOmega);
        float sinOmega = sinf(omega);
        coeff0 = sinf((1.0f - t) * omega) / sinOmega;
        coeff1 = sinf(t * omega) / sinOmega;
    }

    double halfResult = atan2((sinFrom * coeff0) + (coeff1 * sinTo), (cosFrom * coeff0) + (coeff1 * cosTo));

    return (float)(halfResult + halfResult);
}

inline float squareDistance(float x1, float y1, float x2, float y2)
{
    return ((y2 - y1) * (y2 - y1)) + ((x2 - x1) * (x2 - x1));
}

inline void snapRotation360(float& rotation)
{
	if (rotation <= 180.0f) {
		if (rotation < -180.0f) {
			rotation += 360.0f;
		}
	}
	else {
		rotation -= 360.0f;
	}
}

inline void emitSegment(OutlineMesh& mesh, Point a, Point b) {
    u32 base = (u32)mesh.vertices.size();

    glm::vec2 s{a.x, a.y}, e{b.x, b.y};

    mesh.vertices.push_back({s, e, -1.0f, 0.0f});
    mesh.vertices.push_back({s, e,  1.0f, 0.0f});
    mesh.vertices.push_back({s, e, -1.0f, 1.0f});
    mesh.vertices.push_back({s, e,  1.0f, 1.0f});

    mesh.indices.push_back(base + 0);
    mesh.indices.push_back(base + 1);
    mesh.indices.push_back(base + 2);

    mesh.indices.push_back(base + 2);
    mesh.indices.push_back(base + 1);
    mesh.indices.push_back(base + 3);
}

// points must be in order
inline OutlineMesh computeOutlineMeshFromPoints(const std::vector<Point>& points, LineMode mode) {
    OutlineMesh mesh{};

    int n = points.size();
    if (n < 2) return mesh;

    // List
    if (mode == LineMode::List) {
        for (int i = 0; i + 1 < n; i += 2) {
            emitSegment(mesh, points[i], points[i + 1]);
        }
        return mesh;
    }

    // Strip
    for (int i = 0; i + 1 < n; i++) {
        emitSegment(mesh, points[i], points[i + 1]);
    }

    // Loop
    if (mode == LineMode::Loop && n > 2)
        emitSegment(mesh, points.back(), points.front());

    return mesh;
}

template <typename T>
T lerp(const T& from, const T& to, float t) {
    return from + (to - from) * t;
}

template <>
inline Rect lerp<Rect>(const Rect& from, const Rect& to, float t) {
    return Rect(
        from.origin.x   + (to.origin.x   - from.origin.x)   * t,
        from.origin.y   + (to.origin.y   - from.origin.y)   * t,
        from.size.width + (to.size.width - from.size.width) * t,
        from.size.height+ (to.size.height- from.size.height)* t
    );
}

template <>
inline Point lerp<Point>(const Point& from, const Point& to, float t) {
    return Point(
        from.x + (to.x - from.x) * t,
        from.y + (to.y - from.y) * t
    );
}

template <>
inline Size lerp<Size>(const Size& from, const Size& to, float t) {
    return Size(
        from.width  + (to.width   - from.width)  * t,
        from.height + (to.height  - from.height) * t
    );
}

template <>
inline Color3B lerp<Color3B>(const Color3B& from, const Color3B& to, float t) {
    return Color3B(
        std::round(from.r + (to.r - from.r) * t),
        std::round(from.g + (to.g - from.g) * t),
		std::round(from.b + (to.b - from.b) * t)
    );
}

template <>
inline Color4B lerp<Color4B>(const Color4B& from, const Color4B& to, float t) {
    return Color4B(
        std::round(from.r + (to.r - from.r) * t),
        std::round(from.g + (to.g - from.g) * t),
		std::round(from.b + (to.b - from.b) * t),
		std::round(from.a + (to.a - from.a) * t)
    );
}

template <>
inline Color4F lerp<Color4F>(const Color4F& from, const Color4F& to, float t) {
    return Color4F(
        from.r + (to.r - from.r) * t,
        from.g + (to.g - from.g) * t,
		from.b + (to.b - from.b) * t,
		from.a + (to.a - from.a) * t
    );
}

inline float bounceTime(float time) {
    if (time < 1 / 2.75) {
        return 7.5625f * time * time;
    }

    else if (time < 2 / 2.75) {
        time -= 1.5f / 2.75f;
        return 7.5625f * time * time + 0.75f;
    }

    else if (time < 2.5 / 2.75) {
        time -= 2.25f / 2.75f;
        return 7.5625f * time * time + 0.9375f;
    }

    time -= 2.625f / 2.75f;
    return 7.5625f * time * time + 0.984375f;
}

/*
    Easing functions ported from cocos2d-x source.
*/
inline std::function<float(float)> getEasingFunction(const EasingType& easing, float rate = 2.0f, float period = 0.3f) {
    switch (easing) {
        case EasingType::Linear:
            return [](float t) { return t; };
        case EasingType::EaseIn:
            return [rate](float t) { return powf(t, rate); };
        case EasingType::EaseOut:
            return [rate](float t) { return powf(t, 1 / rate); };
        case EasingType::EaseInOut:
            return [rate](float t) {
                t *= 2;
                if (t < 1)
                    return 0.5f * powf(t, rate);
                else
                    return 1.0f - 0.5f * powf(2-t, rate);
            };
        case EasingType::ExponentialIn:
            return [](float t) {
                return t == 0 ? 0 : powf(2, 10 * (t/1 - 1)) - 1 * 0.001f;
            };
        case EasingType::ExponentialOut:
            return [](float t) {
                return t == 1 ? 1 : (-powf(2, -10 * t / 1) + 1);
            };
        case EasingType::ExponentialInOut:
            return [](float t) {
                t /= 0.5f;
                if (t < 1)
                    t = 0.5f * powf(2, 10 * (t - 1));
                else
                    t = 0.5f * (-powf(2, -10 * (t - 1)) + 2);

                return t;
            };
        case EasingType::SineIn:
            return [](float t) {
                return -1 * cosf(t * (float)CC_PI_2) + 1;
            };
        case EasingType::SineOut:
            return [](float t) {
                return sinf(t * (float)CC_PI_2);
            };
        case EasingType::SineInOut:
            return [](float t) {
                return -0.5f * (cosf((float)CC_PI_2 * t) - 1);
            };
        case EasingType::ElasticIn:
            return [period](float t) {
                float newT = 0;
                if (t == 0 || t == 1)
                    newT = t;
                else
                {
                    float s = period / 4;
                    t -= 1;
                    newT = -powf(2, 10 * t) * sinf((t - s) * CC_PI_X_2 / period);
                }

                return newT;
            };
        case EasingType::ElasticOut:
            return [period](float t) {
                float newT = 0;

                if (t == 0 || t == 1)
                    newT = t;
                else
                {
                    float s = period / 4;
                    newT = powf(2, -10 * t) * sinf((t - s) * CC_PI_X_2 / period) + 1;
                }

                return newT;
            };
        case EasingType::ElasticInOut:
            return [period](float t) {
                float newT = 0;

                if (t == 0 || t == 1)
                    newT = t;
                else
                {
                    t *= 2;
                    float p = period == 0.0f ? 0.3f * 1.5f : period;
                    
                    float s = p / 4;

                    t -= 1;
                    if (t < 0)
                        newT = -0.5f * powf(2, 10 * t) * sinf((t -s) * CC_PI_X_2 / p);
                    else
                        newT = powf(2, -10 * t) * sinf((t - s) * CC_PI_X_2 / p) * 0.5f + 1;
                }

                return newT;
            };
        case EasingType::BounceIn:
            return [](float t) {
                return 1 - bounceTime(1 - t);
            };
        case EasingType::BounceOut:
            return [](float t) {
                return bounceTime(t);
            };
        case EasingType::BounceInOut:
            return [](float t) {
                if (t < 0.5f)
                    return (1 - bounceTime(1 - t * 2)) * 0.5f;
                else
                    return bounceTime(t * 2 - 1) * 0.5f + 0.5f;
            };
        case EasingType::BackIn:
            return [](float t) {
                float overshoot = 1.70158f;
                return t * t * ((overshoot + 1) * t - overshoot);
            };
        case EasingType::BackOut:
            return [](float t) {
                float overshoot = 1.70158f;
                t -= 1;
                return t * t * ((overshoot + 1) * t + overshoot) + 1;
            };
        case EasingType::BackInOut:
            return [](float t) {
                float overshoot = 1.70158f * 1.525f;

                t *= 2;
                if (t < 1)
                    return (t * t * ((overshoot + 1) * t - overshoot)) / 2;
                else
                {
                    t -= 2;
                    return (t * t * ((overshoot + 1) * t + overshoot)) / 2 + 1;
                }
            };
        default:
            return nullptr;
    }
}

}