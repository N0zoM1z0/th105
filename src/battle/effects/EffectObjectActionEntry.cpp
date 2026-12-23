#include "battle/effects/EffectIds.hpp"
#include "characters/Character.hpp"
#include "battle/effects/EffectObjectHierarchy.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleLookup.hpp"
#include "engine/Mt19937.hpp"
#include "characters/ScriptRandom.hpp"

using namespace th105;

namespace th105 {

#define MT_BELOW(n) static_cast<float>(mt19937_next_u32() % (n##u))
} // namespace th105

void EffectObject::initialize_effect_action()
{
    switch (current_action) {
    case CommonEffectWrongStanceGuard:
        scale_x = 2.0f;
        scale_y = 2.0f;
        break;
    case CommonEffectBorderCrash:
        rotation_z = MT_BELOW(360);
        break;
    case CommonEffectCounterBanner:
        rotation_z = MT_BELOW(360);
        break;
    case CommonEffectWallBound:
        rotation_z = 90.0f;
        break;
    case CommonEffectShockwave:
        scale_x = 0.1f;
        scale_y = 0.1f;
        break;
    case CommonEffectStoryCardDefeatBanner:
        rotation_z = MT_BELOW(360);
        break;
    case CommonEffectUnusedBanner:
        rotation_z = MT_BELOW(360);
        break;
    case CommonEffectStoryDefeatBanner:
        rotation_z = MT_BELOW(360);
        break;
    case CommonEffectDefeatBanner:
        rotation_z = MT_BELOW(360);
        break;
    case CommonEffectStoryCardCrushBanner:
        rotation_z = MT_BELOW(360);
        break;
    case CommonEffectGuardCancel:
        rotation_z = MT_BELOW(360);
        break;
    case CommonEffectParticleA:
        scale_x = MT_BELOW(200) * 0.01f + 0.1f;
        scale_y = scale_x;
        velocity_x = MT_BELOW(60) - 30.0;
        velocity_y = MT_BELOW(60) - 30.0;
        break;
    case CommonEffectParticleB:
    case CommonEffectParticleC: {
        scale_x = MT_BELOW(1400) * 0.01f + 2.0;
        scale_y = MT_BELOW(300) * 0.01f + 1.0;
        float angle = MT_BELOW(360);
        float speed = MT_BELOW(20) + 5.0;
        velocity_x = lookup_orientation_cosine_quantized_abs(angle) * speed;
        velocity_y = lookup_orientation_sine_quantized_abs(angle) * speed;
        rotation_z = -angle;
        break;
    }
    case CommonEffectComboLimit:
        scale_x = 3.0f;
        scale_y = 3.0f;
        rotation_z = RANDOM_FLOAT(360);
        break;
    case CommonEffectDashRing:
        if (emitter_fighter()->current_action == FighterFlight) {
            if (emitter_fighter()->sequence_index == 1 || emitter_fighter()->sequence_index == 2)
                rotation_z = emitter_fighter()->rotation_z;
            if (emitter_fighter()->current_action == FighterFlight) {
                if (emitter_fighter()->sequence_index == 3 ||
                    emitter_fighter()->sequence_index == 4)
                    rotation_z = emitter_fighter()->rotation_z + 180.0;
            }
        }
        break;
    case CommonEffectWeatherCall:
        rotation_x = 80.0f;
        break;
    case CommonEffectWeatherCallAlternate:
        scale_x = static_cast<float>(RANDOM_FLOAT(15) * 0.1f) + 0.5;
        scale_y = static_cast<float>(RANDOM_FLOAT(10) * 0.1f) + 1.0;
        color_alpha = 0;
        break;
    case CommonEffectSpiritualStrikeRing:
        growth_0 = 1.0f;
        rotation_z = RANDOM_FLOAT(360);
        rotation_x = RANDOM_FLOAT(140) - 70.0;
        rotation_y = RANDOM_FLOAT(140) - 70.0;
        break;
    case CommonEffectSpiritualStrikeBanner:
        unread_float_0 = 1.0f;
        break;
    case CommonEffectFlashAuraGreen:
    case CommonEffectGaugeCardFlash:
    case CommonEffectRepairCardFlash:
        work_float_0 = 0.0f;
        break;
    case CommonEffectPowerAuraGreen:
    case CommonEffectGaugeCardAura:
    case CommonEffectRepairCardAura:
        work_float_0 = 0.0f;
        color_alpha = 0;
        break;
    case CommonEffectCardCrash1:
        rotation_z = RANDOM_FLOAT(360);
        velocity_y = RANDOM_FLOAT(30) * 0.1f + 6.0;
        velocity_x = RANDOM_FLOAT(50) * 0.1f + 10.0;
        emit_effect(CommonEffectCardCrash3, position_x, position_y,
                    static_cast<unsigned char>(facing), 1);
        emit_effect(CommonEffectCardCrash3, position_x, position_y,
                    static_cast<unsigned char>(facing), 1);
        emit_effect(CommonEffectCardCrash4, position_x, position_y,
                    static_cast<unsigned char>(facing), 1);
        emit_effect(CommonEffectCardCrash4, position_x, position_y,
                    static_cast<unsigned char>(facing), 1);
        emit_effect(CommonEffectCardCrash5, position_x, position_y,
                    static_cast<unsigned char>(facing), 1);
        emit_effect(CommonEffectCardCrash5, position_x, position_y,
                    static_cast<unsigned char>(facing), 1);
        emit_effect(CommonEffectCardLevelUp, position_x, position_y,
                    static_cast<unsigned char>(facing), 1);
        dispatch_indexed_event_member(th105::SystemSoundCardCrash);
        break;
    case CommonEffectCardCrash2:
        rotation_z = RANDOM_FLOAT(360);
        velocity_y = 0.0f;
        break;
    case CommonEffectCardCrash3:
    case CommonEffectCardCrash4:
    case CommonEffectCardCrash5:
        rotation_z = RANDOM_FLOAT(360);
        scale_x = RANDOM_FLOAT(60) * 0.01f + 0.7f;
        fade_0 = RANDOM_FLOAT(6) + 4.0;
        spin_1 = 7.0 - RANDOM_FLOAT(14);
        scale_y = scale_x;
        velocity_y = RANDOM_FLOAT(120) * 0.1f + 2.0;
        velocity_x = RANDOM_FLOAT(300) * 0.1f + 20.0;
        break;
    case CommonEffectCardLevelUp:
        rotation_z = RANDOM_FLOAT(360);
        break;
    case CommonEffectBigOrb:
        rotation_z = RANDOM_FLOAT(360);
        break;
    case CommonEffectSmallOrb:
        rotation_z = RANDOM_FLOAT(360);
        break;
    case CommonEffectLight:
        scale_x = RANDOM_FLOAT(100) * 0.01f + 0.5;
        scale_y = scale_x;
        rotation_z = RANDOM_FLOAT(360);
        break;
    case 302:
        rotation_z = 80.0 - RANDOM_FLOAT(25);
        velocity_x = lookup_orientation_cosine_quantized_abs(rotation_z) * 60.0;
        velocity_y = lookup_orientation_sine_quantized_abs(rotation_z) * -60.0;
        break;
    case 303:
        rotation_z = 80.0 - RANDOM_FLOAT(25);
        velocity_x = lookup_orientation_cosine_quantized_abs(rotation_z) * 50.0;
        velocity_y = lookup_orientation_sine_quantized_abs(rotation_z) * -50.0;
        break;
    case 304:
        rotation_z = RANDOM_FLOAT(15) + 30.0;
        color_alpha = 0;
        break;
    case CommonEffectBigOrbAlternate:
        rotation_z = 10.0f;
        color_alpha = 0;
        break;
    case 301:
    case 306:
    case 307:
    case 308:
    case 309:
        rotation_z = 10.0f;
        color_alpha = 0;
        break;
    }
}

namespace th105 {
#undef MT_BELOW
} // namespace th105
