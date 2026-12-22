// JP1.06a51D650: complete target-reviewed action initialization.
#include "battle/effects/EffectIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "characters/FighterCommandBits.hpp"
#include "PatchouliActionInitialization.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include <deque>
#include "characters/RosterFighters.hpp"
#include "characters/patchouli/PatchouliActions.hpp"

using namespace th105;

void Patchouli::finalize_action()
{
    switch (current_action) {
    case FighterWalkForward:
        velocity_x = 4.0f;
        return;

    case FighterWalkBackward:
        velocity_x = -4.0f;
        return;

    case FighterGetUpForward:
        velocity_x = 11.0f;
        return;

    case FighterGetUpBack:
        velocity_x = -11.0f;
        return;

    case FighterFlight:
        reset_transform();
        velocity_x = 0;
        work_short_3 = 0;
        velocity_y = 0;
        acceleration_y = 0.6f;
        work_float_0 = 9.0f;
        work_float_4 = 0;
        return;

    case FighterAttackA:
    case FighterAttackFarA:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        work_flag_0 = 1;
        return;

    case FighterAttack6A:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 1;
        work_flag_0 = 1;
        return;

    case FighterAttack2A:
    case FighterAttackAAA:
    case FighterAttackAAAA:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAttack3A:
        carry_dash_momentum = 0;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case FighterDashAttackA:
        carry_dash_momentum = 0;
        velocity_x = 10.0f;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterAirAttackA:
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 3;
        return;

    case FighterAirAttack6A:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        work_flag_0 = 1;
        acceleration_y = 0;
        return;

    case FighterAirAttack2A:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case FighterAirAttack8A:
        attack_state.remaining_hits = 0;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case FighterAirDiveAttack:
        velocity_x = 0;
        work_short_0 = 0;
        velocity_y = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 99;
        acceleration_y = 0.5f;
        return;

    case FighterAttackAA:
        work_short_0 = 0;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 3;
        return;

    case FighterShotB:
    case FighterShot6B:
    case FighterShot2B:
    case FighterShot4B:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        return;

    case FighterAirShotB:
    case FighterAirShot2B:
    case FighterAirShot4B:
    case FighterAirShot6C:
        attack_state.collision_result = 0;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_flag_0 = 1;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case FighterDashShotB:
        velocity_y = 0;
        work_short_0 = 0;
        carry_dash_momentum = 0;
        velocity_x = 10.0f;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 3;
        acceleration_y = 0;
        return;

    case FighterShotC:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 1;
        return;

    case FighterShot6C:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_flag_0 = 1;
        return;

    case FighterShot2C:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case FighterAirShotC:
        acceleration_y = 0;
        attack_state.collision_result = 0;
        velocity_x *= 0.2f;
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 1;
        velocity_y *= 0.2f;
        return;

    case FighterAirShot2C:
        attack_state.collision_result = 0;
        work_short_4 = 0;
        attack_state.remaining_hits = 1;
        return;

    case FighterDashShotC:
        velocity_x = 8.5f;
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 1;
        return;

    case PatchouliSkillSummerRed:
    case PatchouliSkillSummerRed + SkillStrong:
    case PatchouliSkillSummerRed + SkillAirborne:
    case PatchouliSkillSummerRed + SkillAirborneStrong:
        work_flag_0 = 1;
        attack_state.skill_index = 0;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case PatchouliSkillSummerFlame:
    case PatchouliSkillSummerFlame + SkillStrong:
        attack_state.skill_index = 5;
        work_flag_0 = 1;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case PatchouliSkillWinterElement:
    case PatchouliSkillWinterElement + SkillStrong:
        attack_state.skill_index = 1;
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        work_short_0 = 0;
        attack_state.collision_result = th105::CollisionHitConfirm;
        return;

    case PatchouliSkillCondensedBubble:
    case PatchouliSkillCondensedBubble + SkillStrong:
        attack_state.skill_index = 6;
        zero_velocity_acceleration();
        attack_state.remaining_hits = 0;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        work_short_0 = 0;
        return;

    case PatchouliSkillSpringWind:
    case PatchouliSkillSpringWind + SkillStrong:
        attack_state.skill_index = 2;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 0;
        return;

    case PatchouliSkillSpringWind + SkillAirborne:
        attack_state.collision_result = 0;
        work_flag_0 = 0;
        attack_state.skill_index = 2;
        attack_state.remaining_hits = 1;
        return;

    case PatchouliSkillFlashOfSpring:
    case PatchouliSkillFlashOfSpring + SkillStrong:
        attack_state.skill_index = 6;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case PatchouliSkillAutumnEdge:
    case PatchouliSkillAutumnEdge + SkillStrong:
        attack_state.skill_index = 3;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_float_2 = 0;
        work_short_1 = 0;
        work_flag_0 = 1;
        return;

    case PatchouliSkillAutumnBlade:
    case PatchouliSkillAutumnBlade + SkillStrong:
        attack_state.skill_index = 8;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case PatchouliSkillAutumnBlade + SkillAirborne:
    case PatchouliSkillAutumnBlade + SkillAirborneStrong:
        attack_state.skill_index = 8;
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        acceleration_y = 0;
        velocity_x *= 0.2f;
        velocity_y *= 0.2f;
        return;

    case PatchouliSkillDoyouSpear:
    case PatchouliSkillDoyouSpear + SkillStrong:
        attack_state.skill_index = 4;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_float_2 = 0;
        work_short_1 = 0;
        work_flag_0 = 1;
        return;

    case PatchouliSkillEmeraldCity:
    case PatchouliSkillEmeraldCity + SkillStrong:
        attack_state.skill_index = 10;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        work_flag_0 = 1;
        return;

    case PatchouliSpellStElmoPillar:
    case PatchouliSpellSilentSelene:
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case PatchouliSpellNoachianDeluge:
    case PatchouliSpellNoachianDeluge + SpellAirborne:
        work_short_0 = 0;
        work_float_0 = 10.0f;
        work_short_1 = 0;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case PatchouliSpellElementalHarvester:
        work_short_0 = 0;
        attack_state.collision_result = 0;
        attack_state.remaining_hits = 99;
        zero_velocity_acceleration();
        return;

    case PatchouliSpellRoyalFlare:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        return;

    case CAST_ELEMENT_ORBS:
    case PatchouliSpellJellyfishPrincess:
        zero_velocity_acceleration();
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        return;

    case PatchouliSpellSatelliteHimawari:
        zero_velocity_acceleration();
        carry_dash_momentum = 0;
        return;

    case PatchouliSpellPhotosynthesis:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case FighterSpellActionFirst + 12:
    case FighterSpellActionFirst + 15:
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        work_flag_0 = 1;
        return;

    case FighterSpellActionFirst + 13:
        attack_state.collision_result = 0;
        work_flag_0 = 1;
        return;

    case FIGHTER_USE_SKILL_CARD: {
        emit_effect(CommonEffectCardUse, position_x, static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1);
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_4 = hand[0].record_id;
        attack_state.collision_result = th105::CollisionHitConfirm;
        zero_velocity_acceleration();
        const int card = work_short_4;
        switch (card) {
        case SKILL_CARD_FIRST_ID:
            if (++learned_skill_levels[0] == 0) {
                learned_skill_levels[0] = 1;
            }
            if (learned_skill_levels[0] >= 5) {
                learned_skill_levels[0] = 4;
            }
            learned_skill_levels[5] = -1;
            learned_skill_levels[10] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 1:
            if (++learned_skill_levels[1] == 0) {
                learned_skill_levels[1] = 1;
            }
            if (learned_skill_levels[1] >= 5) {
                learned_skill_levels[1] = 4;
            }
            learned_skill_levels[6] = -1;
            learned_skill_levels[11] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 2:
            if (++learned_skill_levels[2] == 0) {
                learned_skill_levels[2] = 1;
            }
            if (learned_skill_levels[2] >= 5) {
                learned_skill_levels[2] = 4;
            }
            learned_skill_levels[7] = -1;
            learned_skill_levels[12] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 3:
            if (++learned_skill_levels[3] == 0) {
                learned_skill_levels[3] = 1;
            }
            if (learned_skill_levels[3] >= 5) {
                learned_skill_levels[3] = 4;
            }
            learned_skill_levels[8] = -1;
            learned_skill_levels[13] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 4:
            if (++learned_skill_levels[4] == 0) {
                learned_skill_levels[4] = 1;
            }
            if (learned_skill_levels[4] >= 5) {
                learned_skill_levels[4] = 4;
            }
            learned_skill_levels[14] = -1;
            learned_skill_levels[9] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 5:
            if (++learned_skill_levels[5] == 0) {
                learned_skill_levels[5] = 1;
            }
            if (learned_skill_levels[5] >= 5) {
                learned_skill_levels[5] = 4;
            }
            learned_skill_levels[0] = -1;
            learned_skill_levels[10] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 6:
            if (++learned_skill_levels[6] == 0) {
                learned_skill_levels[6] = 1;
            }
            if (learned_skill_levels[6] >= 5) {
                learned_skill_levels[6] = 4;
            }
            learned_skill_levels[1] = -1;
            learned_skill_levels[11] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 7:
            if (++learned_skill_levels[7] == 0) {
                learned_skill_levels[7] = 1;
            }
            if (learned_skill_levels[7] >= 5) {
                learned_skill_levels[7] = 4;
            }
            learned_skill_levels[2] = -1;
            learned_skill_levels[12] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 8:
            if (++learned_skill_levels[8] == 0) {
                learned_skill_levels[8] = 1;
            }
            if (learned_skill_levels[8] >= 5) {
                learned_skill_levels[8] = 4;
            }
            learned_skill_levels[3] = -1;
            learned_skill_levels[13] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 9:
            if (++learned_skill_levels[9] == 0) {
                learned_skill_levels[9] = 1;
            }
            if (learned_skill_levels[9] >= 5) {
                learned_skill_levels[9] = 4;
            }
            learned_skill_levels[4] = -1;
            learned_skill_levels[14] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 10:
            if (++learned_skill_levels[10] == 0) {
                learned_skill_levels[10] = 1;
            }
            if (learned_skill_levels[10] >= 5) {
                learned_skill_levels[10] = 4;
            }
            learned_skill_levels[0] = -1;
            learned_skill_levels[5] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 11:
            if (++learned_skill_levels[11] == 0) {
                learned_skill_levels[11] = 1;
            }
            if (learned_skill_levels[11] >= 5) {
                learned_skill_levels[11] = 4;
            }
            learned_skill_levels[1] = -1;
            learned_skill_levels[6] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 12:
            if (++learned_skill_levels[12] == 0) {
                learned_skill_levels[12] = 1;
            }
            if (learned_skill_levels[12] >= 5) {
                learned_skill_levels[12] = 4;
            }
            learned_skill_levels[2] = -1;
            learned_skill_levels[7] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 13:
            if (++learned_skill_levels[13] == 0) {
                learned_skill_levels[13] = 1;
            }
            if (learned_skill_levels[13] >= 5) {
                learned_skill_levels[13] = 4;
            }
            learned_skill_levels[3] = -1;
            learned_skill_levels[8] = -1;
            break;

        case SKILL_CARD_FIRST_ID + 14:
            if (++learned_skill_levels[14] == 0) {
                learned_skill_levels[14] = 1;
            }
            if (learned_skill_levels[14] >= 5) {
                learned_skill_levels[14] = 4;
            }
            learned_skill_levels[4] = -1;
            learned_skill_levels[9] = -1;
            break;
        }
        emit_effect(skill_card_activation_effect(card), position_x, position_y, 1, 1);
        dispatch_indexed_sequence_window(0, 1, 60);
        return;
    }

    case FighterStoryIdle:
        return;

    case FighterStoryJump:
    case FighterStoryJump + 1:
    case FighterStoryJump + 2:
        if (carry_dash_momentum == 0) {
            zero_velocity_acceleration();
        }
        return;

    case FighterStoryFall:
    case FighterStoryDashForward:
        zero_velocity_acceleration();
        return;

    case FighterStoryWalkForward:
        velocity_x = 6.0f;
        return;

    case FighterStoryWalkBackward:
        velocity_x = -6.0f;
        return;

    case FighterStoryDashBack:
        velocity_x = 0;
        work_short_0 = 0;
        return;

    case FighterStoryLand:
        work_short_0 = 0;
        return;

    case PatchouliAkibaSummerPattern:
        zero_velocity_acceleration();
        work_float_1 = 0;
        return;

    case PatchouliJellyfishPrincessPatternA: {
        const double y = position_y;
        if (stage_surface_height_at_x(this) >= y) {
            zero_velocity_acceleration();
        }
        return;
    }

    case PatchouliJellyfishPrincessPatternB: {
        const double y = position_y;
        if (stage_surface_height_at_x(this) >= y) {
            zero_velocity_acceleration();
        }
        return;
    }

    case PatchouliSunshineReflectorPattern:
        zero_velocity_acceleration();
        story_spell_result_eligible = 1;
        set_story_card_banner(-1);
        publish_texture_state(2, -1);
        restore_health_to_max();
        control_step = 0;
        control_phase = 1;
        cpu_input_plan = CPU_PLAN_UNSELECTED;
        control_delay = 0;
        cpu_combo_roll = 0;
        dispatch_indexed_event_member(SystemSoundSpellDeclare);
        return;

    case FighterStoryEntrance:
        zero_velocity_acceleration();
        acceleration_y = 0.4f;
        work_short_0 = 0;
        return;

    case FighterStoryAltEntrance:
        zero_velocity_acceleration();
        acceleration_y = 0.4f;
        work_short_0 = 0;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}
