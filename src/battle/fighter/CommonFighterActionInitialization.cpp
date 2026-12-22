// JP1.06a 0x477830, exact.
#include "battle/effects/EffectIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "characters/FighterCommandBits.hpp"
#include <deque>
#include "characters/CharacterEx.hpp"

namespace th105 {
#define FACING_BYTE static_cast<unsigned char>(facing)
void CharacterEx::initialize_common_action_entry()
{
    switch (current_action) {
    case FighterStand:
    case FighterCrouchDown:
    case FighterCrouch:
    case FighterStandUp:
        if (carry_dash_momentum == 0)
            zero_velocity_acceleration();
        return;

    case FighterNeutralJump:
        if ((primary_command_flags&COMMAND_HIGH_JUMP_NEUTRAL) || (input_d>0 && input_vertical < 0 && input_horizontal == 0)) {
            set_action(FighterHighJumpNeutral);
            return;
        }
        if (carry_dash_momentum == 0)
            zero_velocity_acceleration();
        acceleration_y = 0;
        return;

    case FighterForwardJump:
        if ((primary_command_flags&COMMAND_HIGH_JUMP_FORWARD) || (input_d>0 && input_vertical < 0 && facing*input_horizontal>0))
            set_action(FighterHighJumpForward);
        else {
            if (carry_dash_momentum == 0)
                zero_velocity_acceleration();
            acceleration_y = 0;
        }
        return;

    case FighterBackwardJump:
        if ((primary_command_flags&COMMAND_HIGH_JUMP_BACK) || (input_d>0 && input_vertical < 0 && facing*input_horizontal < 0))
            set_action(FighterHighJumpBack);
        else {
            if (carry_dash_momentum == 0)
                zero_velocity_acceleration();
            acceleration_y = 0;
        }
        return;

    case FighterLand:
        dispatch_indexed_event_member(SystemSoundLand);
        zero_velocity_acceleration();
        return;

    case FighterStandingHitFirst:
    case FighterAlternateStandingHitFirst + 1:
    case FighterCrouchingHitFirst + 1:
        velocity_x = -15.0f;
        velocity_y = 0;
        attack_state.hit_velocity_x = 0;
        attack_state.hit_velocity_y = 0;
        rotation_z = 0;
        return;

    case FighterStandingHitFirst + 1:
        velocity_x = -20.0f;
        velocity_y = 0;
        attack_state.hit_velocity_x = 0;
        attack_state.hit_velocity_y = 0;
        rotation_z = 0;
        return;

    case FighterStandingHitFirst + 3:
        work_short_0 = 0;
        work_short_1 = 0;
        // The raw case53 prefix falls into the separate case52 literal load.

    case FighterStandingHitFirst + 2:
        velocity_x = -25.0f;
        velocity_y = 0;
        attack_state.hit_velocity_x = 0;
        attack_state.hit_velocity_y = 0;
        rotation_z = 0;
        return;

    case FighterStandingHitFirst + 4:
    case FighterAlternateStandingHitFirst + 4:
    case FighterCrouchingHitFirst + 4:
        velocity_x = 0;
        velocity_y = 0;
        attack_state.hit_velocity_x = 0;
        attack_state.hit_velocity_y = 0;
        rotation_z = 0;
        return;

    case FighterStandingHitFirst + 5:
    case FighterAlternateStandingHitFirst + 2:
    case FighterAlternateStandingHitFirst + 5:
    case FighterCrouchingHitFirst + 2:
    case FighterCrouchingHitFirst + 5:
        velocity_x = -20.0f;
        velocity_y = 0;
        attack_state.hit_velocity_x = 0;
        attack_state.hit_velocity_y = 0;
        rotation_z = 0;
        return;

    case FighterAlternateStandingHitFirst:
    case FighterCrouchingHitFirst:
        velocity_x = -10.0f;
        velocity_y = 0;
        attack_state.hit_velocity_x = 0;
        attack_state.hit_velocity_y = 0;
        rotation_z = 0;
        return;

    case FighterAlternateStandingHitFirst + 3:
    case FighterCrouchingHitFirst + 3:
        work_short_0 = 0;
        work_short_1 = 0;
        velocity_x = -25.0f;
        velocity_y = 0;
        attack_state.hit_velocity_x = 0;
        attack_state.hit_velocity_y = 0;
        rotation_z = 0;
        return;

    case FighterAirHit:
        work_short_0 = 0;
        velocity_x = -attack_state.hit_velocity_x;
        velocity_y = attack_state.hit_velocity_y;
        acceleration_y = 0.8f;
        if (velocity_x>0)
            work_short_0 = 1;
        if (velocity_x < 0)
            work_short_0 = -1;
        rotation_z = 0;
        return;

    case FighterAirHitLaunched:
        velocity_x = -attack_state.hit_velocity_x;
        velocity_y = attack_state.hit_velocity_y;
        acceleration_y = 0.5f;
        work_short_0 = 7;
        rotation_z = 0;
        return;

    case FighterAirHitHeavyFall:
        velocity_x = -attack_state.hit_velocity_x;
        velocity_y = attack_state.hit_velocity_y;
        acceleration_y = 1.3f;
        rotation_z = 0;
        return;

    case FighterAirHitBlownBack:
    case FighterAirHitBlownBackGroundBounce:
        velocity_x = -attack_state.hit_velocity_x;
        velocity_y = attack_state.hit_velocity_y;
        acceleration_y = 0.8f;
        work_short_0 = 7;
        rotation_z = 0;
        return;

    case FighterAirHitLaunchedWallBounce:
    case FighterAirHitBlownBackWallBounce:
        velocity_x = -attack_state.hit_velocity_x;
        velocity_y = attack_state.hit_velocity_y;
        acceleration_y = 0.8f;
        rotation_z = 0;
        return;

    case FighterWallSlam:
        advance_secondary_event_effect_cycle();
        for (int i = 0; i < 5; ++i)
            emit_effect(CommonEffectSmallOrb, position_x, static_cast<float>(position_y + 100.0), FACING_BYTE, 1);
        ++work_short_0;
        center_x = default_center_x;
        center_y = default_center_y;
        attack_state.hit_stop = 5;
        emit_effect(CommonEffectWallImpact, static_cast<float>(position_x-facing * 50), static_cast<float>(position_y + 100.0), FACING_BYTE, 1);
        emit_effect(CommonEffectWallBound, static_cast<float>(position_x-facing * 50), static_cast<float>(position_y + 100.0), FACING_BYTE, 1);
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0;
        publish_battle_layout_scalar(2.0f);
        dispatch_indexed_event_member(SystemSoundImpact);
        rotation_z = 0;
        return;

    case FighterAirHitSpinning:
        velocity_x = -attack_state.hit_velocity_x;
        velocity_y = attack_state.hit_velocity_y;
        acceleration_y = 0.8f;
        center_x = default_center_x;
        center_y = default_center_y;
        rotation_z = 0;
        return;

    case FighterWallBounce:
        advance_secondary_event_effect_cycle();
        for (int i = 0; i < 5; ++i)
            emit_effect(CommonEffectSmallOrb, position_x, position_y, FACING_BYTE, 1);
        ++work_short_0;
        velocity_x = 0;
        velocity_y = 0;
        acceleration_y = 0;
        publish_battle_layout_scalar(4.0f);
        dispatch_indexed_event_member(SystemSoundImpact);
        emit_effect(CommonEffectWallImpact, static_cast<float>(position_x-facing * 50), static_cast<float>(position_y + 100.0), FACING_BYTE, 1);
        emit_effect(CommonEffectWallBound, static_cast<float>(position_x-facing * 50), static_cast<float>(position_y + 100.0), FACING_BYTE, 1);
        rotation_z = 0;
        return;

    case FighterGroundBounce:
        advance_secondary_event_effect_cycle();
        emit_effect(CommonEffectGroundBound, position_x, position_y, FACING_BYTE, -1);
        for (int i = 0; i < 5; ++i)
            emit_effect(CommonEffectSmallOrb, position_x, static_cast<float>(position_y + 100.0), FACING_BYTE, 1);
        rotation_z = 0;
        return;

    case FighterGroundImpact:
        advance_secondary_event_effect_cycle();
        emit_effect(CommonEffectGroundBound, position_x, position_y, FACING_BYTE, -1);
        for (int i = 0; i < 5; ++i)
            emit_effect(CommonEffectSmallOrb, position_x, position_y, FACING_BYTE, 1);
        rotation_z = 0;
        return;

    case FighterKnockedDown:
        zero_velocity_acceleration();
        air_action_count = 0;
        work_short_0 = 0;
        return;

    case FighterDefeated:
        zero_velocity_acceleration();
        work_float_0 = 0;
        work_float_1 = 0;
        work_float_2 = 0;
        air_action_count = 0;
        work_float_3 = 0;
        work_short_0 = 0;
        work_float_4 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        work_short_3 = 0;
        work_short_4 = 0;
        return;

    case FighterGroundStagger:
        velocity_x = -11.0f;
        work_short_0 = 0;
        velocity_y = 0;
        rotation_z = 0;
        return;

    case FighterGroundGuardCrush:
    case FighterGroundGuardCrushAlternate:
        velocity_x = -12.0f;
        work_short_0 = 0;
        velocity_y = 0;
        rotation_z = 0;
        return;

    case FighterAirGuardCrush:
        velocity_x = -10.0f;
        velocity_y = 14.0f;
        acceleration_y = 0.5f;
        rotation_z = 0;
        return;

    case FighterStoryCardCrush:
        velocity_x = -10.0f;
        velocity_y = 14.0f;
        acceleration_y = 0.5f;
        return;

    case FighterStandingGuardFirst:
    case FighterCrouchingGuardFirst:
        work_short_0 = 0;
        velocity_x = -6.0f;
        velocity_y = 0;
        attack_state.collision_result = 0;
        return;

    case FighterStandingGuardFirst + 1:
    case FighterCrouchingGuardFirst + 1:
        work_short_0 = 0;
        velocity_x = -10.0f;
        velocity_y = 0;
        attack_state.collision_result = 0;
        return;

    case FighterStandingGuardFirst + 2:
    case FighterCrouchingGuardFirst + 2:
        work_short_0 = 0;
        velocity_x = -13.0f;
        velocity_y = 0;
        attack_state.collision_result = 0;
        return;

    case FighterStandingGuardFirst + 3:
    case FighterCrouchingGuardFirst + 3:
        work_short_0 = 0;
        velocity_x = -14.5f;
        velocity_y = 0;
        attack_state.collision_result = 0;
        return;

    case FighterAirGuard:
        velocity_x = -6.0f;
        work_short_0 = 7;
        velocity_y = 14.0f;
        work_short_1 = 0;
        acceleration_y = 0.75f;
        return;

    case FighterStandingWrongStanceGuardFirst:
    case FighterCrouchingWrongStanceGuardFirst:
        work_short_0 = 0;
        velocity_x = -12.0f;
        velocity_y = 0;
        attack_state.collision_result = 0;
        return;

    case FighterStandingWrongStanceGuardFirst + 1:
    case FighterCrouchingWrongStanceGuardFirst + 1:
        work_short_0 = 0;
        velocity_x = -20.0f;
        velocity_y = 0;
        attack_state.collision_result = 0;
        return;

    case FighterStandingWrongStanceGuardFirst + 2:
    case FighterCrouchingWrongStanceGuardFirst + 2:
        work_short_0 = 0;
        velocity_x = -26.0f;
        velocity_y = 0;
        attack_state.collision_result = 0;
        return;

    case FighterStandingWrongStanceGuardFirst + 3:
    case FighterCrouchingWrongStanceGuardFirst + 3:
        work_short_0 = 0;
        velocity_x = -29.0f;
        velocity_y = 0;
        attack_state.collision_result = 0;
        return;

    case FighterAirGuardShallow:
        velocity_x = -6.0f;
        work_short_0 = 7;
        velocity_y = 8.0f;
        acceleration_y = 0.75f;
        return;

    case FighterAirRecoverForward:
        zero_velocity_acceleration();
        velocity_x = 8.0f;
        velocity_y = 12.5f;
        acceleration_y = 0.75f;
        emit_effect(CommonEffectRecover, position_x, static_cast<float>(position_y + 100.0), FACING_BYTE, 1);
        rotation_z = 0;
        return;

    case FighterAirRecoverBackward:
        zero_velocity_acceleration();
        velocity_x = -8.0f;
        velocity_y = 12.5f;
        acceleration_y = 0.75f;
        emit_effect(CommonEffectRecover, position_x, static_cast<float>(position_y + 100.0), FACING_BYTE, 1);
        rotation_z = 0;
        return;

    case FighterGetUpForward:
    case FighterGetUpBack:
    case FighterGetUp:
        zero_velocity_acceleration();
        return;

    case FighterGroundDashForward:
        carry_dash_momentum = 1;
        // The target case200 prefix joins the201..203 actual clear/reset tail.

    case FighterGroundDashBack:
    case FighterAirDashForward:
    case FighterAirDashBack:
        zero_velocity_acceleration();
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        return;

    case FighterHighJumpNeutral:
    case FighterHighJumpForward:
    case FighterHighJumpBack:
    case FighterDashHighJump:
    case FighterDashHighJumpForward:
        if (carry_dash_momentum == 0)
            zero_velocity_acceleration();
        acceleration_y = 0;
        return;

    case FighterBorderEscapeJump:
    case FighterBorderEscapeJumpForward:
    case FighterBorderEscapeJumpBack:
        zero_velocity_acceleration();
        emit_effect(CommonEffectGuardCancel, position_x, static_cast<float>(position_y + 100.0), FACING_BYTE, 1);
        return;

    case FighterGroundBorderEscapeForward:
        carry_dash_momentum = 1;
        zero_velocity_acceleration();
        emit_effect(CommonEffectGuardCancel, position_x, static_cast<float>(position_y + 100.0), FACING_BYTE, 1);
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        return;

    case FighterGroundBorderEscapeBack:
        zero_velocity_acceleration();
        emit_effect(CommonEffectGuardCancel, position_x, static_cast<float>(position_y + 100.0), FACING_BYTE, 1);
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        return;

    case FighterAirBorderEscapeBack:
    case FighterAirBorderEscapeForward:
        zero_velocity_acceleration();
        emit_effect(CommonEffectGuardCancel, position_x, static_cast<float>(position_y + 100.0), FACING_BYTE, 1);
        work_short_0 = 0;
        work_short_1 = 0;
        work_short_2 = 0;
        return;

    case FIGHTER_USE_SKILL_CARD: {
        emit_effect(CommonEffectCardUse, position_x, static_cast<float>(position_y + 100.0), FACING_BYTE, 1);
        work_short_0 = 0;
        work_short_1 = 0;
        if (hand_count>0) {
            work_short_4 = hand[0].record_id;
            attack_state.collision_result = CollisionHitConfirm;
            zero_velocity_acceleration();
            // Skill card N raises the form at index N and locks (-1) the other
            // forms of the same command, which sit 4, 8 and 12 entries apart.
            switch (work_short_4) {
            case SKILL_CARD_FIRST_ID:
                if (++learned_skill_levels[0] == 0)
                    learned_skill_levels[0] = 1;
                if (learned_skill_levels[0] >= 5)
                    learned_skill_levels[0] = 4;
                learned_skill_levels[4] = -1;
                learned_skill_levels[8] = -1;
                learned_skill_levels[12] = -1;
                break;

            case SKILL_CARD_FIRST_ID + 1:
                if (++learned_skill_levels[1] == 0)
                    learned_skill_levels[1] = 1;
                if (learned_skill_levels[1] >= 5)
                    learned_skill_levels[1] = 4;
                learned_skill_levels[5] = -1;
                learned_skill_levels[9] = -1;
                learned_skill_levels[13] = -1;
                break;

            case SKILL_CARD_FIRST_ID + 2:
                if (++learned_skill_levels[2] == 0)
                    learned_skill_levels[2] = 1;
                if (learned_skill_levels[2] >= 5)
                    learned_skill_levels[2] = 4;
                learned_skill_levels[6] = -1;
                learned_skill_levels[10] = -1;
                learned_skill_levels[14] = -1;
                break;

            case SKILL_CARD_FIRST_ID + 3:
                if (++learned_skill_levels[3] == 0)
                    learned_skill_levels[3] = 1;
                if (learned_skill_levels[3] >= 5)
                    learned_skill_levels[3] = 4;
                learned_skill_levels[7] = -1;
                learned_skill_levels[11] = -1;
                learned_skill_levels[15] = -1;
                break;

            case SKILL_CARD_FIRST_ID + 4:
                if (++learned_skill_levels[4] == 0)
                    learned_skill_levels[4] = 1;
                if (learned_skill_levels[4] >= 5)
                    learned_skill_levels[4] = 4;
                learned_skill_levels[0] = -1;
                learned_skill_levels[8] = -1;
                learned_skill_levels[12] = -1;
                break;

            case SKILL_CARD_FIRST_ID + 5:
                if (++learned_skill_levels[5] == 0)
                    learned_skill_levels[5] = 1;
                if (learned_skill_levels[5] >= 5)
                    learned_skill_levels[5] = 4;
                learned_skill_levels[1] = -1;
                learned_skill_levels[9] = -1;
                learned_skill_levels[13] = -1;
                break;

            case SKILL_CARD_FIRST_ID + 6:
                if (++learned_skill_levels[6] == 0)
                    learned_skill_levels[6] = 1;
                if (learned_skill_levels[6] >= 5)
                    learned_skill_levels[6] = 4;
                learned_skill_levels[2] = -1;
                learned_skill_levels[10] = -1;
                learned_skill_levels[14] = -1;
                break;

            case SKILL_CARD_FIRST_ID + 7:
                if (++learned_skill_levels[7] == 0)
                    learned_skill_levels[7] = 1;
                if (learned_skill_levels[7] >= 5)
                    learned_skill_levels[7] = 4;
                learned_skill_levels[3] = -1;
                learned_skill_levels[11] = -1;
                learned_skill_levels[15] = -1;
                break;

            case SKILL_CARD_FIRST_ID + 8:
                if (++learned_skill_levels[8] == 0)
                    learned_skill_levels[8] = 1;
                if (learned_skill_levels[8] >= 5)
                    learned_skill_levels[8] = 4;
                learned_skill_levels[0] = -1;
                learned_skill_levels[4] = -1;
                learned_skill_levels[12] = -1;
                break;

            case SKILL_CARD_FIRST_ID + 9:
                if (++learned_skill_levels[9] == 0)
                    learned_skill_levels[9] = 1;
                if (learned_skill_levels[9] >= 5)
                    learned_skill_levels[9] = 4;
                learned_skill_levels[1] = -1;
                learned_skill_levels[5] = -1;
                learned_skill_levels[13] = -1;
                break;

            case SKILL_CARD_FIRST_ID + 10:
                if (++learned_skill_levels[10] == 0)
                    learned_skill_levels[10] = 1;
                if (learned_skill_levels[10] >= 5)
                    learned_skill_levels[10] = 4;
                learned_skill_levels[2] = -1;
                learned_skill_levels[6] = -1;
                learned_skill_levels[14] = -1;
                break;

            case SKILL_CARD_FIRST_ID + 11:
                if (++learned_skill_levels[11] == 0)
                    learned_skill_levels[11] = 1;
                if (learned_skill_levels[11] >= 5)
                    learned_skill_levels[11] = 4;
                learned_skill_levels[3] = -1;
                learned_skill_levels[7] = -1;
                learned_skill_levels[15] = -1;
                break;

            case SKILL_CARD_FIRST_ID + 12:
                if (++learned_skill_levels[12] == 0)
                    learned_skill_levels[12] = 1;
                if (learned_skill_levels[12] >= 5)
                    learned_skill_levels[12] = 4;
                learned_skill_levels[0] = -1;
                learned_skill_levels[4] = -1;
                learned_skill_levels[8] = -1;
                break;

            case SKILL_CARD_FIRST_ID + 13:
                if (++learned_skill_levels[13] == 0)
                    learned_skill_levels[13] = 1;
                if (learned_skill_levels[13] >= 5)
                    learned_skill_levels[13] = 4;
                learned_skill_levels[1] = -1;
                learned_skill_levels[5] = -1;
                learned_skill_levels[9] = -1;
                break;

            case SKILL_CARD_FIRST_ID + 14:
                if (++learned_skill_levels[14] == 0)
                    learned_skill_levels[14] = 1;
                if (learned_skill_levels[14] >= 5)
                    learned_skill_levels[14] = 4;
                learned_skill_levels[2] = -1;
                learned_skill_levels[6] = -1;
                learned_skill_levels[10] = -1;
                break;

            case SKILL_CARD_FIRST_ID + 15:
                if (++learned_skill_levels[15] == 0)
                    learned_skill_levels[15] = 1;
                if (learned_skill_levels[15] >= 5)
                    learned_skill_levels[15] = 4;
                learned_skill_levels[3] = -1;
                learned_skill_levels[7] = -1;
                learned_skill_levels[11] = -1;
                break;
            }
        }
        emit_effect(skill_card_activation_effect(work_short_4), position_x, position_y, 1, 1);
        dispatch_indexed_sequence_window(0, 1, 60);
        return;
    }

    case FIGHTER_USE_WEATHER_CARD:
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        return;

    case FIGHTER_USE_GAUGE_CARD:
        emit_effect(CommonEffectCardUse, position_x, static_cast<float>(position_y + 100.0), FACING_BYTE, 1);
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        dispatch_indexed_sequence_window(0, 1, 60);
        return;

    case FIGHTER_USE_HEALING_CARD:
        emit_effect(CommonEffectCardUse, position_x, static_cast<float>(position_y + 100.0), FACING_BYTE, 1);
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        dispatch_indexed_sequence_window(0, 1, 60);
        return;

    case FIGHTER_USE_SPIRIT_REPAIR_CARD:
        emit_effect(CommonEffectCardUse, position_x, static_cast<float>(position_y + 100.0), FACING_BYTE, 1);
        work_short_0 = 0;
        work_short_1 = 0;
        attack_state.collision_result = CollisionHitConfirm;
        zero_velocity_acceleration();
        dispatch_indexed_sequence_window(0, 1, 60);
        return;

    case FIGHTER_USE_SPIRITUAL_STRIKE_CARD:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        zero_velocity_acceleration();
        dispatch_indexed_sequence_window(0, 1, 60);
        return;

    case FIGHTER_USE_GUARD_REVERSAL_CARD:
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        carry_dash_momentum = 0;
        zero_velocity_acceleration();
        emit_effect(CommonEffectGuardCancel, position_x, static_cast<float>(position_y + 100.0), FACING_BYTE, 1);
        pending_time_stop = 15;
        dispatch_indexed_sequence_window(0, 1, 60);
        return;

    case FighterStoryIdle:
        zero_velocity_acceleration();
        acceleration_y = 0;
        attack_state.collision_result = CollisionHitConfirm;
        return;

    case FighterStoryJump:
    case FighterStoryJump + 1:
    case FighterStoryJump + 2:
        zero_velocity_acceleration();
        acceleration_y = 0;
        return;

    case FighterStoryFall:
        if (acceleration_y == 0.0f)
            acceleration_y = 0.5f;
        return;

    case FighterStoryWalkForward:
        zero_velocity_acceleration();
        velocity_x = motion_x;
        return;

    case FighterStoryWalkBackward:
        zero_velocity_acceleration();
        velocity_x = motion_y;
        return;

    case FighterStoryLand:
        dispatch_indexed_event_member(SystemSoundLand);
        zero_velocity_acceleration();
        return;

    case FighterStoryExitPose:
        work_short_4 = 0;
        zero_velocity_acceleration();
        return;

    case FighterStoryHighLeap:
        work_short_0 = 0;
        zero_velocity_acceleration();
        return;

    case FighterStoryEntranceLeap:
        work_short_0 = 0;
        return;

    case FighterStoryReturnRight:
    case FighterStoryReturnLeft:
        work_float_0 = 0;
        zero_velocity_acceleration();
        return;

    default:
        return;
    }
}
#undef FACING_BYTE
}
