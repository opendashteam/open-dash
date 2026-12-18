#pragma once

#include "../engine/nodes/CircleWave.h"
#include "../engine/nodes/Lightning.h"
#include "../engine/core/types.h"

namespace opendash::constants
{
    inline constexpr int MinSecondaryGroundID = 8;
    inline constexpr float SwingFireMiddleSize = 0.96000004f;
    inline constexpr float SwingFireTopBottomSize = 0.72f;

    namespace player {
        inline constexpr float PhysicsFrameRate     = 60.0f;
        inline constexpr float RotationDuration     = 26.0f / 60.0f;
        inline constexpr float RotationDurationMini = 20.0f / 60.0f;

        inline constexpr float SpeedNormal  = 0.9f;
        inline constexpr float SpeedSlow    = 0.7f;
        inline constexpr float SpeedFast    = 1.1f;
        inline constexpr float SpeedFaster  = 1.3f;
        inline constexpr float SpeedFastest = 1.6f;

        inline constexpr float GravityNormal   = 0.958199f;
        inline constexpr double GravitySlow    = 0.940199;
        inline constexpr double GravityFast    = 0.957199;
        inline constexpr double GravityFastest = 0.961199;

        inline constexpr float JumpVelocityNormal    = 11.180032f;
        inline constexpr double JumpVelocitySlow     = 10.620032;
        inline constexpr double JumpVelocityFast     = 11.420032;
        inline constexpr double JumpVelocityFastest  = 11.230032;

        inline constexpr float TimeModNormal    = 5.770002f;
        inline constexpr double TimeModSlow     = 5.980002;
        inline constexpr double TimeModFast     = 5.870002;
        inline constexpr double TimeModFastest  = 6.000002;

        inline constexpr float StickDistanceClassic = 5.0f;
        inline constexpr float StickDistancePlatformer = 10.0f;
        inline constexpr float PlayerSqueezeToleranceClassic = 0.7f;
        inline constexpr float PlayerSqueezeTolerancePlatformer = 0.8f;
        inline constexpr float BlockInset = 0.3f;

        inline constexpr float RespawnBlinkDuration = 0.4f;
        inline constexpr engine::u32 RespawnBlinks  = 4;

        inline constexpr engine::Size HitboxSizeDefault = {30.0f, 30.0f};
        inline constexpr engine::Size HitboxSizeSpider = {27.0f, 27.0f};
        inline constexpr engine::Size HitboxSizeWave = {10.0f, 10.0f};
    }

    namespace colors {
        inline constexpr engine::Color3B DefaultGroundColor{0, 102, 255};
        inline constexpr engine::Color3B DefaultBackgroundColor{40, 126, 255};
    }

    namespace presets {

        // LIGHTNING PRESETS //

        inline constexpr engine::LightningPreset LightningEffect100KeyChest {
            .lineWidth = 5,
            .color = engine::Color3B::Magenta,
            .displacement = LightningDefaultDisplacement
        };
        inline constexpr engine::LightningPreset LightningEffectWraithUnlock {
            .lineWidth = 5,
            .color = engine::Color3B::Green,
            .displacement = LightningDefaultDisplacement
        };
        inline constexpr engine::LightningPreset LightningEffectMiniSizePortal {
            .lineWidth = 5,
            .color = engine::Color3B::HotPink,
            .displacement = LightningDefaultDisplacement
        };
        inline constexpr engine::LightningPreset LightningEffectNormalSizePortal {
            .lineWidth = 5,
            .color = engine::Color3B::MintGreen,
            .displacement = LightningDefaultDisplacement
        };
        inline constexpr engine::LightningPreset LightningEffectCheckpointActivation {
            .lineWidth = 5,
            .color = engine::Color3B::White, // inherits the checkpoint object's color
            .displacement = LightningDefaultDisplacement
        };
        inline constexpr engine::LightningPreset LightningEffectTeleportPortal {
            .lineWidth = 4,
            .color = engine::Color3B::White, // inherits the primary player color
            .displacement = 100
        };

        // CIRCLE WAVE PRESETS //

        inline constexpr engine::CircleWavePreset CircleEffectJumpPadGeneric {
            .startRadius = 10.0f,
            .endRadius   = 40.0f,
            .duration    = 0.25f,
            .fadeIn      = false
        };
        inline constexpr engine::CircleWavePreset CircleEffectRedJumpPadBig { // When not mini and red jump pad
            .startRadius = 12.0f,
            .endRadius   = 40.0f,
            .duration    = 0.25f,
            .fadeIn      = false
        };
        inline constexpr engine::CircleWavePreset CircleEffectPlayerSpawn {
            .startRadius = 70.0f,
            .endRadius   = 2.0f,
            .duration    = 0.3f,
            .fadeIn      = true,
            .circleMode  = engine::CircleMode::Outline
        };
        inline constexpr engine::CircleWavePreset CircleEffectJumpRingEnter {
            .startRadius = 5.0f,
            .endRadius   = 55.0f,
            .duration    = 0.25f,
            .fadeIn      = false,
            .circleMode  = engine::CircleMode::Outline
        };
        inline constexpr engine::CircleWavePreset CircleEffectDualModeEnter {
            .startRadius = 50.0f,
            .endRadius   = 2.0f,
            .duration    = 0.25f,
            .fadeIn      = true
        };
        inline constexpr engine::CircleWavePreset CircleEffectBecameMiniSize {
            .startRadius = 50.0f,
            .endRadius   = 2.0f,
            .duration    = 0.25f,
            .fadeIn      = true,
            .color       = engine::Color3B::HotPink
        };
        inline constexpr engine::CircleWavePreset CircleEffectBecameNormalSize {
            .startRadius = 10.0f,
            .endRadius   = 40.0f,
            .duration    = 0.3f,
            .fadeIn      = false,
            .color       = engine::Color3B::MintGreen
        };
        inline constexpr engine::CircleWavePreset CircleEffectJumpRingHitGeneric {
            .startRadius = 35.0f,
            .endRadius   = 5.0f,
            .duration    = 0.35f,
            .fadeIn      = true,
            .easeOut     = true
        };
        inline constexpr engine::CircleWavePreset CircleEffectRedJumpRingHit {
            .startRadius = 42.0f,
            .endRadius   = 5.0f,
            .duration    = 0.35f,
            .fadeIn      = true,
            .easeOut     = true
        };
        inline constexpr engine::CircleWavePreset CircleEffectPortalSize {
            .startRadius = 45.0f,
            .endRadius   = 5.0f,
            .duration    = 0.3f,
            .fadeIn      = true,
        };
        inline constexpr engine::CircleWavePreset CircleEffectPortalGravityFlipped {
            .startRadius = 45.0f,
            .endRadius   = 5.0f,
            .duration    = 0.3f,
            .fadeIn      = true,
            .color       = engine::Color3B::GoldenYellow
        };
        inline constexpr engine::CircleWavePreset CircleEffectPortalGravityRestored {
            .startRadius = 45.0f,
            .endRadius   = 5.0f,
            .duration    = 0.3f,
            .fadeIn      = true,
            .color       = engine::Color3B::VividBlue
        };
        inline constexpr engine::CircleWavePreset CircleEffectPortalSwing {
            .startRadius = 50.0f,
            .endRadius   = 5.0f,
            .duration    = 0.3f,
            .fadeIn      = true,
            .color       = engine::Color3B::GoldenYellow
        };
        inline constexpr engine::CircleWavePreset CircleEffectPortalSpider {
            .startRadius = 50.0f,
            .endRadius   = 5.0f,
            .duration    = 0.3f,
            .fadeIn      = true,
            .color       = engine::Color3B::VividRed
        };
        inline constexpr engine::CircleWavePreset CircleEffectPortalShip {
            .startRadius = 50.0f,
            .endRadius   = 5.0f,
            .duration    = 0.3f,
            .fadeIn      = true,
            .color       = engine::Color3B::Magenta
        };
        inline constexpr engine::CircleWavePreset CircleEffectPortalUFO {
            .startRadius = 50.0f,
            .endRadius   = 5.0f,
            .duration    = 0.3f,
            .fadeIn      = true,
            .color       = engine::Color3B::GoldenYellow
        };
        inline constexpr engine::CircleWavePreset CircleEffectPortalWave {
            .startRadius = 50.0f,
            .endRadius   = 5.0f,
            .duration    = 0.3f,
            .fadeIn      = true,
            .color       = engine::Color3B::GoldenYellow            
        };
        inline constexpr engine::CircleWavePreset CircleEffectPortalWaveExtra {
            .startRadius = 10.0f,
            .endRadius   = 60.0f,
            .duration    = 0.4f,
            .fadeIn      = false,
            .circleMode  = engine::CircleMode::Outline
        };
        inline constexpr engine::CircleWavePreset CircleEffectPortalBall {
            .startRadius = 50.0f,
            .endRadius   = 5.0f,
            .duration    = 0.3f,
            .fadeIn      = true,
            .color       = engine::Color3B::VividRed
        };
        inline constexpr engine::CircleWavePreset CircleEffectPortalMirrorOrange {
            .startRadius = 50.0f,
            .endRadius   = 5.0f,
            .duration    = 0.3f,
            .fadeIn      = true,
            .color       = engine::Color3B::BrightOrange
        };
        inline constexpr engine::CircleWavePreset CircleEffectPortalMirrorBlue {
            .startRadius = 50.0f,
            .endRadius   = 5.0f,
            .duration    = 0.3f,
            .fadeIn      = true,
            .color       = engine::Color3B::Cyan
        };
        inline constexpr engine::CircleWavePreset CircleEffectPortalTeleportOrange {
            .startRadius = 50.0f,
            .endRadius   = 5.0f,
            .duration    = 0.3f,
            .fadeIn      = true,
            .color       = engine::Color3B::GoldenYellow
        };
        inline constexpr engine::CircleWavePreset CircleEffectPortalTeleportBlue {
            .startRadius = 50.0f,
            .endRadius   = 5.0f,
            .duration    = 0.3f,
            .fadeIn      = true,
            .color       = engine::Color3B::Cyan
        };
        inline constexpr engine::CircleWavePreset CircleEffectPortalDualOff {
            .startRadius = 50.0f,
            .endRadius   = 5.0f,
            .duration    = 0.3f,
            .fadeIn      = true,
            .color       = engine::Color3B::NeonGreen
        };
    }
}