#include "battle/effects/EffectIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "characters/Character.hpp"
#include "battle/WeatherIds.hpp"
#include "battle/effects/EffectObjectHierarchy.hpp"
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleLookup.hpp"
#include "engine/Mt19937.hpp"
#include "characters/ScriptRandom.hpp"

using namespace th105;

namespace th105 {

#define MT_BELOW(n) (mt19937_next_u32() % (n##u))
#define BURST(count, id)                                                                    \
    {                                                                                       \
        for (int repeat = count; repeat != 0; --repeat) {                                   \
            emit_effect(id, position_x, position_y, static_cast<unsigned char>(facing), 1); \
        }                                                                                   \
    }
#define PAIRS(count)                                                   \
    {                                                                  \
        for (int repeat = count; repeat != 0; --repeat) {              \
            emit_effect(CommonEffectParticleB, position_x, position_y, \
                        static_cast<unsigned char>(facing), 1);        \
            emit_effect(CommonEffectParticleC, position_x, position_y, \
                        static_cast<unsigned char>(facing), 1);        \
        }                                                              \
    }
#define FINISH                            \
    {                                     \
        if (advance_frame_and_dispatch()) \
            --active;                     \
        return;                           \
    }
#define KILL      \
    {             \
        --active; \
        return;   \
    }
} // namespace th105

void EffectObject::update_action()
{
    short action = current_action;
    switch (action) {
    case CommonEffectHitA:
        if (sequence_time == 0) {
            rotation_z = MT_BELOW(360);
            BURST(4, CommonEffectParticleA);
        }
        FINISH;
    case CommonEffectHitA + 1:
        if (sequence_time == 0) {
            rotation_z = MT_BELOW(360);
            BURST(6, CommonEffectParticleA);
            PAIRS(3);
        }
        FINISH;
    case CommonEffectHitA + 2:
        if (sequence_time == 0) {
            rotation_z = MT_BELOW(360);
            emit_effect(CommonEffectRingA, position_x, position_y,
                        static_cast<unsigned char>(facing), 1);
            BURST(8, CommonEffectParticleA);
            PAIRS(6);
        }
        FINISH;
    case CommonEffectHitA + 3:
        if (sequence_time == 0) {
            rotation_z = MT_BELOW(360);
            emit_effect(CommonEffectRingAAlternate, position_x, position_y,
                        static_cast<unsigned char>(facing), 1);
            BURST(10, CommonEffectParticleA);
            PAIRS(6);
        }
        FINISH;
    case CommonEffectHitB:
        if (sequence_time == 0) {
            rotation_z = MT_BELOW(360);
            BURST(4, CommonEffectParticleA);
        }
        FINISH;
    case CommonEffectHitB + 1:
        if (sequence_time == 0) {
            rotation_z = MT_BELOW(360);
            BURST(6, CommonEffectParticleA);
            PAIRS(3);
        }
        FINISH;
    case CommonEffectHitB + 2:
        if (sequence_time == 0) {
            rotation_z = MT_BELOW(360);
            emit_effect(CommonEffectRingA, position_x, position_y,
                        static_cast<unsigned char>(facing), 1);
            BURST(8, CommonEffectParticleA);
            PAIRS(3);
        }
        scale_x += 0.1f;
        scale_y = scale_x;
        FINISH;
    case CommonEffectHitB + 3:
        if (sequence_time == 0) {
            rotation_z = MT_BELOW(360);
            emit_effect(CommonEffectRingA, position_x, position_y,
                        static_cast<unsigned char>(facing), 1);
            BURST(10, CommonEffectParticleA);
            PAIRS(5);
        }
        scale_x += 0.1f;
        scale_y = scale_x;
        FINISH;
    case CommonEffectHitB + 4:
        if (sequence_time == 0) {
            const double angle = static_cast<float>(MT_BELOW(40)) - 20.0;
            rotation_z = angle;
        }
        FINISH;
    case CommonEffectHitB + 5:
        if (sequence_time == 0)
            rotation_z = static_cast<float>(MT_BELOW(40)) - 20.0;
        FINISH;
    case CommonEffectHitB + 6:
        if (sequence_time == 0)
            rotation_z = static_cast<float>(MT_BELOW(40)) - 20.0;
        FINISH;
    case CommonEffectHitB + 7:
        if (sequence_time == 0)
            rotation_z = static_cast<float>(MT_BELOW(40)) - 20.0;
        FINISH;
    case CommonEffectHitC:
        if (sequence_time == 0) {
            emit_effect(CommonEffectRingB, position_x, position_y,
                        static_cast<unsigned char>(facing), 1);
            rotation_z = MT_BELOW(360);
            BURST(4, CommonEffectParticleB);
        }
        FINISH;
    case CommonEffectHitC + 1:
        if (sequence_time == 0) {
            rotation_z = MT_BELOW(360);
            emit_effect(CommonEffectRingC, position_x, position_y,
                        static_cast<unsigned char>(facing), 1);
            BURST(6, CommonEffectParticleB);
        }
        FINISH;
    case CommonEffectHitD:
        if (sequence_time == 0)
            rotation_z = MT_BELOW(360);
        break;
    case CommonEffectHitD + 1:
        if (sequence_time == 0)
            rotation_z = MT_BELOW(360);
        break;
    case CommonEffectWallImpact:
        if (sequence_time == 0)
            rotation_z = MT_BELOW(360);
        break;
    case CommonEffectGuard:
        if (sequence_time == 0) {
            BURST(4, CommonEffectParticleA);
        }
        FINISH;
    case CommonEffectWrongStanceGuard:
        if (sequence_time == 0) {
            BURST(4, CommonEffectParticleC);
        }
        FINISH;
    case CommonEffectGraze:
        if (sequence_time == 0) {
            dispatch_indexed_event_member(th105::SystemSoundGraze);
            BURST(3, CommonEffectParticleA);
        }
        FINISH;
    case CommonEffectBorderCrash: {
        if (sequence_time == 0) {
            dispatch_indexed_event_member(th105::SystemSoundBorderCrash);
            emit_effect(CommonEffectRingAAlternate, position_x, position_y,
                        static_cast<unsigned char>(facing), 1);
            BURST(16, CommonEffectParticleA);
            PAIRS(8);
            BURST(3, CommonEffectBigOrb);
            BURST(6, CommonEffectSmallOrb);
        }
        unsigned char alpha = color_alpha;
        rotation_z += 5.0;
        scale_x += 0.3f;
        scale_y += 0.3f;
        if (alpha <= 10)
            KILL;
        color_alpha = alpha - 10;
        color_red -= 10;
        color_green -= 10;
        FINISH;
    }
    case CommonEffectCounterBanner: {
        if (sequence_time == 0) {
            dispatch_indexed_event_member(th105::SystemSoundCounter);
            emit_effect(CommonEffectRingAAlternate, position_x, position_y,
                        static_cast<unsigned char>(facing), 1);
            BURST(8, CommonEffectParticleA);
            PAIRS(4);
        }
        scale_x += 0.3f;
        scale_y += 0.3f;
        if (color_alpha <= 10)
            KILL;
        color_alpha -= 10;
        FINISH;
    }
    case CommonEffectGroundBound:
    case CommonEffectWallBound: {
        unsigned char alpha = color_alpha;
        scale_x += 0.4f;
        scale_y = scale_x;
        if (alpha > 20)
            color_alpha = alpha - 20;
        else
            --active;
        FINISH;
    }
    case CommonEffectRecover:
        if (sequence_time == 0)
            dispatch_indexed_event_member(th105::SystemSoundRecover);
        scale_x += 0.3f;
        scale_y += 0.3f;
        if (color_alpha <= 20)
            KILL;
        color_alpha -= 20;
        color_red -= 20;
        color_green -= 20;
        FINISH;
    case CommonEffectShockwave: {
        if (sequence_time == 0) {
            dispatch_indexed_event_member(th105::SystemSoundShockwave);
            emit_effect(CommonEffectRecoverAlternate, position_x, position_y,
                        static_cast<unsigned char>(facing), 1);
        }
        unsigned char alpha = color_alpha;
        scale_x += 0.2f;
        scale_y += 0.2f;
        if (alpha <= 25)
            KILL;
        color_alpha = alpha - 25;
        color_red -= 25;
        color_green -= 25;
        FINISH;
    }
    case CommonEffectSuperJump:
        if (sequence_time == 0) {
            dispatch_indexed_event_member(th105::SystemSoundRecover);
            emit_effect(CommonEffectShockwaveAlternate, position_x, position_y,
                        static_cast<unsigned char>(facing), -1);
        }
        scale_x += 0.1f;
        scale_y += 0.15f;
        FINISH;
    case CommonEffectStoryCardDefeatBanner: {
        if (sequence_time == 0) {
            dispatch_indexed_event_member(th105::SystemSoundStoryCardDefeat);
            emit_effect(CommonEffectRingAAlternate, position_x, position_y,
                        static_cast<unsigned char>(facing), 1);
            BURST(16, CommonEffectParticleA);
            PAIRS(8);
        }
        scale_x += 0.3f;
        scale_y += 0.3f;
        if (color_alpha <= 10)
            KILL;
        color_alpha -= 10;
        FINISH;
    }
    case CommonEffectUnusedBanner: {
        if (sequence_time == 0) {
            emit_effect(CommonEffectRingAAlternate, position_x, position_y,
                        static_cast<unsigned char>(facing), 1);
            BURST(16, CommonEffectParticleA);
            PAIRS(8);
        }
        scale_x += 0.3f;
        scale_y += 0.3f;
        if (color_alpha <= 10)
            KILL;
        color_alpha -= 10;
        FINISH;
    }
    case CommonEffectStoryDefeatBanner: {
        if (sequence_time == 0) {
            emit_effect(CommonEffectRingAAlternate, position_x, position_y,
                        static_cast<unsigned char>(facing), 1);
            BURST(16, CommonEffectParticleA);
            PAIRS(8);
        }
        scale_x += 0.3f;
        scale_y += 0.3f;
        if (color_alpha <= 10)
            KILL;
        color_alpha -= 10;
        FINISH;
    }
    case CommonEffectDefeatBanner: {
        if (sequence_time == 0) {
            emit_effect(CommonEffectRingAAlternate, position_x, position_y,
                        static_cast<unsigned char>(facing), 1);
            BURST(16, CommonEffectParticleA);
            PAIRS(8);
        }
        scale_x += 0.3f;
        scale_y += 0.3f;
        if (color_alpha <= 10)
            KILL;
        color_alpha -= 10;
        FINISH;
    }
    case CommonEffectStoryCardCrushBanner: {
        if (sequence_time == 0) {
            emit_effect(CommonEffectRingAAlternate, position_x, position_y,
                        static_cast<unsigned char>(facing), 1);
            BURST(16, CommonEffectParticleA);
            PAIRS(8);
        }
        scale_x += 0.3f;
        scale_y += 0.3f;
        if (color_alpha <= 10)
            KILL;
        color_alpha -= 10;
        FINISH;
    }
    case CommonEffectGuardCancel: {
        if (sequence_time == 0)
            dispatch_indexed_event_member(th105::SystemSoundGuardCancel);
        unsigned char alpha = color_alpha;
        scale_x += 0.3f;
        scale_y += 0.3f;
        if (alpha <= 15)
            KILL;
        rotation_z -= 25.0;
        color_alpha = alpha - 15;
        color_green -= 15;
        color_blue -= 15;
        break;
    }
    case CommonEffectWeatherCardCancel: {
        if (sequence_time == 0)
            dispatch_indexed_event_member(SystemSoundWeatherChange);
        unsigned char alpha = color_alpha;
        scale_x += 0.3f;
        scale_y += 0.3f;
        if (alpha <= 15)
            KILL;
        rotation_z -= 25.0;
        color_alpha = alpha - 15;
        color_green -= 15;
        color_blue -= 15;
        break;
    }
    case CommonEffectCardUse:
        if (sequence_time == 0)
            dispatch_indexed_event_member(th105::SystemSoundCardUse);
        if (frame_index == 0) {
            scale_x *= 0.8f;
            scale_y = scale_x;
        }
        if (frame_index == 1) {
            unsigned char alpha = color_alpha;
            scale_x += 0.3f;
            scale_y = scale_x;
            rotation_z -= 25.0;
            if (alpha <= 15)
                KILL;
            color_alpha = alpha - 15;
            color_blue -= 15;
        }
        FINISH;
    case CommonEffectRingA:
        scale_x += 0.5;
        scale_y = scale_x;
        if (color_alpha > 20) {
            color_alpha -= 20;
            color_red -= 20;
            color_green -= 20;
        } else
            --active;
        FINISH;
    case CommonEffectParticleA:
        velocity_y -= 1.0;
        position_x = velocity_x + position_x;
        position_y = position_y + velocity_y;
        if (velocity_y < 0.0 && position_y < 0.0 && MT_BELOW(100) < 15)
            velocity_y = -velocity_y * 0.5;
        if (color_alpha <= 20)
            KILL;
        color_alpha -= 20;
        color_red -= 20;
        color_green -= 20;
        scale_x *= 0.8f;
        scale_y = scale_x;
        if (scale_x <= 0.0)
            KILL;
        FINISH;
    case CommonEffectParticleB:
    case CommonEffectParticleC: {
        unsigned char alpha = color_alpha;
        position_x = facing * velocity_x + position_x;
        position_y = velocity_y + position_y;
        if (alpha > 10)
            color_alpha = alpha - 10;
        else
            --active;
        scale_y *= 0.98f;
        scale_x += 0.05f;
        FINISH;
    }
    case CommonEffectRingAAlternate:
        scale_x += 1.25;
        scale_y = scale_x;
        if (color_alpha > 20) {
            color_alpha -= 20;
            color_red -= 20;
            color_green -= 20;
        } else
            --active;
        FINISH;
    case CommonEffectRingB: {
        unsigned char alpha = color_alpha;
        scale_x += 0.15f;
        scale_y = scale_x;
        if (alpha > 15) {
            color_alpha = alpha - 15;
            color_red -= 15;
            color_green -= 15;
        } else
            --active;
        FINISH;
    }
    case CommonEffectShockwaveAlternate:
    case CommonEffectRingC:
        scale_x += 0.4f;
        scale_y = scale_x;
        if (color_alpha > 20) {
            color_alpha -= 20;
            color_red -= 20;
            color_green -= 20;
        } else
            --active;
        FINISH;
    case CommonEffectComboLimit:
    case CommonEffectComboLimitB: {
        th105::Character *context = emitter_fighter();
        if (!context)
            KILL;
        position_x = context->position_x;
        position_y = context->position_y + 100.0;
        if (action == CommonEffectComboLimit)
            rotation_z += 1.0;
        else
            rotation_z -= 1.0;
        scale_x -= 0.3f;
        scale_y -= 0.3f;
        if (scale_x < 1.0) {
            scale_x = 1.0f;
            scale_y = 1.0f;
        }
        if (frame_index == 0 &&
            (context->limit < 100 || context->current_action == FighterDefeated)) {
            frame_index = 1;
            frame_timer = 0;
            return;
        }
        if (frame_index == 1) {
            if (color_alpha <= 20)
                KILL;
            color_alpha -= 20;
            color_red -= 20;
            color_green -= 20;
        }
        FINISH;
    }
    case CommonEffectRecoverAlternate: {
        unsigned char alpha = color_alpha;
        scale_x += 0.4f;
        scale_y += 0.4f;
        if (alpha <= 15)
            KILL;
        color_alpha = alpha - 15;
        color_red -= 15;
        color_green -= 15;
        FINISH;
    }
    case CommonEffectSpellCall:
        if (sequence_time == 0) {
            rotation_z = MT_BELOW(360);
            scale_x = 2.0f;
            scale_y = 2.0f;
        }
        rotation_z += 2.0;
        if (frame_index == 41) {
            if (color_alpha < 5)
                KILL;
            color_alpha -= 5;
        }
        FINISH;
    case CommonEffectDashLine:
        if (sequence_time == 0)
            velocity_y = -10.0f;
        if (color_alpha < 15)
            KILL;
        color_alpha -= 15;
        color_red -= 15;
        color_green -= 15;
        position_y = velocity_y + position_y;
        FINISH;
    case CommonEffectDashLineAlternate:
        if (sequence_time == 0)
            velocity_x = -10.0f;
        if (color_alpha < 15)
            KILL;
        color_alpha -= 15;
        color_red -= 15;
        color_green -= 15;
        position_x = facing * velocity_x + position_x;
        FINISH;
    case CommonEffectDashRing: {
        unsigned char alpha = color_alpha;
        scale_x += 0.2f;
        scale_y = scale_x;
        if (alpha < 25)
            KILL;
        color_alpha = alpha - 25;
        color_red -= 25;
        color_green -= 25;
        FINISH;
    }
    case CommonEffectDashBurst:
        FINISH;
    case CommonEffectSmokeB:
        FINISH;
    case CommonEffectSmokeA:
        FINISH;
    case CommonEffectSmokeD:
        FINISH;
    case CommonEffectLevel1: {
        int time = sequence_time;
        if (time == 0)
            velocity_y = 20.0f;
        velocity_y -= 1.0;
        if (velocity_y < 1.0)
            velocity_y = 1.0f;
        scale_x += 0.1f;
        if (scale_x > 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (time >= 60) {
            if (color_alpha <= 15)
                KILL;
            color_alpha -= 15;
        }
        position_y = velocity_y + position_y;
        FINISH;
    }
    case CommonEffectLevel2: {
        int time = sequence_time;
        if (time == 0)
            velocity_y = 20.0f;
        velocity_y -= 1.0;
        if (velocity_y < 1.0)
            velocity_y = 1.0f;
        scale_x += 0.1f;
        if (scale_x > 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (time >= 60) {
            if (color_alpha <= 15)
                KILL;
            color_alpha -= 15;
        }
        position_y = velocity_y + position_y;
        FINISH;
    }
    case CommonEffectLevel3: {
        int time = sequence_time;
        if (time == 0)
            velocity_y = 20.0f;
        velocity_y -= 1.0;
        if (velocity_y < 1.0)
            velocity_y = 1.0f;
        scale_x += 0.1f;
        if (scale_x > 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (time >= 60) {
            if (color_alpha <= 15)
                KILL;
            color_alpha -= 15;
        }
        position_y = velocity_y + position_y;
        FINISH;
    }
    case CommonEffectLevelMax: {
        int time = sequence_time;
        if (time == 0)
            velocity_y = 20.0f;
        velocity_y -= 1.0;
        if (velocity_y < 1.0)
            velocity_y = 1.0f;
        scale_x += 0.1f;
        if (scale_x > 1.0)
            scale_x = 1.0f;
        scale_y = scale_x;
        if (time >= 60) {
            if (color_alpha <= 15)
                KILL;
            color_alpha -= 15;
        }
        position_y = velocity_y + position_y;
        FINISH;
    }
    case CommonEffectWeatherCallAlternate:
        scale_x -= 0.005f;
        scale_y += 0.02f;
        position_y += 15.0;
        color_alpha = lookup_orientation_sine(6 * sequence_time) * 255.0;
        if (6 * sequence_time >= 180)
            KILL;
        FINISH;
    case CommonEffectSpiritualStrikeRing: {
        unsigned char alpha = color_alpha;
        scale_x = growth_0 * 0.5 + scale_x;
        growth_0 *= 0.94f;
        scale_y = scale_x;
        if (alpha < 5)
            KILL;
        color_alpha = alpha - 5;
        color_red -= 5;
        color_green -= 5;
        FINISH;
    }
    case CommonEffectSpiritualStrikeAura: {
        unsigned char alpha = color_alpha;
        scale_x *= 0.85f;
        scale_y = scale_x;
        if (alpha < 15)
            KILL;
        color_alpha = alpha - 15;
        color_red -= 15;
        color_green -= 15;
        FINISH;
    }
    case CommonEffectWeatherCall: {
        unsigned char alpha = color_alpha;
        scale_x += 0.3f;
        scale_y = scale_x;
        if (alpha < 15)
            KILL;
        color_alpha = alpha - 15;
        FINISH;
    }
    case CommonEffectSpiritualStrikeBanner: {
        unsigned char alpha = color_alpha;
        scale_x += 0.3f;
        scale_y = scale_x;
        if (alpha < 15)
            KILL;
        color_alpha = alpha - 15;
        FINISH;
    }
    case CommonEffectFlashAuraGreen: {
        unsigned char alpha = color_alpha;
        scale_x += 0.15f;
        scale_y = scale_x;
        if (alpha < 15)
            KILL;
        color_alpha = alpha - 15;
        FINISH;
    }
    case CommonEffectGaugeCardFlash: {
        unsigned char alpha = color_alpha;
        scale_x += 0.15f;
        scale_y = scale_x;
        if (alpha < 15)
            KILL;
        color_alpha = alpha - 15;
        FINISH;
    }
    case CommonEffectRepairCardFlash: {
        unsigned char alpha = color_alpha;
        scale_x += 0.15f;
        scale_y = scale_x;
        if (alpha < 15)
            KILL;
        color_alpha = alpha - 15;
        FINISH;
    }
    case CommonEffectPowerAuraGreen:
    case CommonEffectGaugeCardAura:
    case CommonEffectRepairCardAura:
        if (phase_0 == 0.0) {
            if (color_alpha < 240)
                color_alpha += 15;
            else {
                color_alpha = 255;
                phase_0 = 1.0f;
            }
        } else {
            if (color_alpha < 15)
                KILL;
            color_alpha -= 15;
        }
        position_y += 10.0;
        FINISH;
    case CommonEffectCardCrash1: {
        if (sequence_time >= 25) {
            if (color_alpha < 15)
                KILL;
            color_alpha -= 15;
        }
        if (sequence_time % 6 == 0)
            emit_effect(CommonEffectCardCrash2, position_x, position_y,
                        static_cast<unsigned char>(facing), -1);
        rotation_z += 6.0;
        velocity_y -= 0.3f;
        velocity_x *= 0.96f;
        if (position_y + velocity_y <= 0.0 && velocity_y < 0.0)
            velocity_y = -velocity_y;
        position_x = velocity_x * facing + position_x;
        position_y = velocity_y + position_y;
        FINISH;
    }
    case CommonEffectCardCrash2:
        if (color_alpha < 15)
            KILL;
        color_alpha -= 15;
        velocity_y -= 0.005f;
        position_y = velocity_y + position_y;
        FINISH;
    case CommonEffectCardCrash3:
    case CommonEffectCardCrash4:
    case CommonEffectCardCrash5: {
        signed char decay = fade_0;
        unsigned char alpha = color_alpha;
        if (alpha < decay)
            KILL;
        color_alpha = alpha - decay;
        rotation_z = spin_1 + rotation_z;
        velocity_y -= 0.3f;
        velocity_x *= 0.92f;
        if (position_y + velocity_y <= 0.0 && velocity_y < 0.0)
            velocity_y = -velocity_y;
        position_x = velocity_x * facing + position_x;
        position_y = velocity_y + position_y;
        FINISH;
    }
    case CommonEffectCardLevelUp:
        if (color_alpha < 15)
            KILL;
        rotation_z -= 15.0;
        color_alpha -= 15;
        scale_x += 0.3f;
        scale_y = scale_x;
        FINISH;
    case CommonEffectBigOrb:
        if (sequence_time == 0) {
            float speed = RANDOM_FLOAT(10) + 5.0;
            set_velocity_polar(-RANDOM_FLOAT(180), speed);
        }
        rotation_z += 6.0;
        velocity_y -= 0.5;
        if (RANDOM_BELOW(100) < 20)
            emit_effect(CommonEffectLight, position_x, position_y,
                        static_cast<unsigned char>(facing), 1);
        if (velocity_y < 0.0 && position_y < 0.0) {
            if (RANDOM_BELOW(100) < 20)
                velocity_y = -velocity_y * 0.5;
            sequence_time = 60;
        }
        if (sequence_time > 60) {
            if (color_alpha >= 15)
                color_alpha -= 15;
            else {
                if (g_weather == WEATHER_NONE) {
                    g_weather_timer += 40;
                    if (g_weather_timer > 999)
                        g_weather_timer = 999;
                } else if (g_weather_timer >= 41)
                    g_weather_timer -= 40;
                else
                    g_weather_timer = 1;
                dispatch_indexed_event_member(th105::SystemSoundWeatherOrbAbsorbed);
                KILL;
            }
        }
        position_x = facing * velocity_x + position_x;
        position_y = velocity_y + position_y;
        FINISH;
    case CommonEffectSmallOrb:
        if (sequence_time == 0) {
            float speed = RANDOM_FLOAT(8) + 4.0;
            set_velocity_polar(-RANDOM_FLOAT(180), speed);
        }
        rotation_z -= 12.0;
        velocity_y -= 0.25;
        if (RANDOM_BELOW(100) < 10)
            emit_effect(CommonEffectLight, position_x, position_y,
                        static_cast<unsigned char>(facing), 1);
        if (velocity_y < 0.0 && position_y < 0.0) {
            if (RANDOM_BELOW(100) < 20)
                velocity_y = -velocity_y * 0.5;
            sequence_time = 60;
        }
        if (sequence_time > 60) {
            if (color_alpha >= 15)
                color_alpha -= 15;
            else {
                if (g_weather == WEATHER_NONE) {
                    g_weather_timer += 5;
                    if (g_weather_timer > 999)
                        g_weather_timer = 999;
                } else if (g_weather_timer >= 6)
                    g_weather_timer -= 5;
                else
                    g_weather_timer = 1;
                dispatch_indexed_event_member(th105::SystemSoundWeatherOrbAbsorbed);
                KILL;
            }
        }
        position_x = facing * velocity_x + position_x;
        position_y = velocity_y + position_y;
        FINISH;
    case CommonEffectLight:
        if (sequence_time == 0)
            set_velocity_polar(-RANDOM_FLOAT(360), 1.0f);
        velocity_y -= 0.05f;
        if (scale_x > 0.0) {
            scale_x -= 0.01f;
            scale_y -= 0.01f;
        }
        if (color_alpha >= 15) {
            color_alpha -= 15;
            color_blue -= 10;
            position_x = facing * velocity_x + position_x;
            color_green -= 10;
            position_y = velocity_y + position_y;
            FINISH;
        }
        KILL;
    case CommonEffectBigOrbAlternate:
        advance_frame_and_dispatch();
        return;
    default:
        return;
    }
    if (advance_frame_and_dispatch())
        --active;
}

namespace th105 {
#undef KILL
#undef FINISH
#undef PAIRS
#undef BURST
#undef MT_BELOW
} // namespace th105
