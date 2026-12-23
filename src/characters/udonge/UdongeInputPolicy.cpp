#include "input/InputButtonIndex.hpp"
#include "battle/spell/Spell.hpp"
#include "characters/udonge/UdongeInputPolicy.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/Collision.hpp"
#include <cmath>
#include "characters/RosterFighters.hpp"
#include "characters/udonge/UdongeActions.hpp"
#include "characters/InputPolicyMacros.hpp"

using namespace th105;
void Udonge::dispatch_input()
{
    short const window = attack_state.sequence_block->input_window_or_clash_rank;
    unsigned const flags = attack_state.collision_frame->state_flags;
    unsigned const allow_attack_input = flags & PatAllowFighterAttackInput;
    unsigned const movement_override = flags & PatFighterMovementInputOverride;
    if (input_ab == 1 && current_action <= FighterSkillActionLast) {
        input_ab = 4;
        rotate_front_spell_sequence_entry_to_back();
        return;
    }
    if (allow_attack_input || movement_override) {
        if (secondary_command_flags >= FIGHTER_ACTION_REQUEST_FIRST &&
            secondary_command_flags < FIGHTER_ACTION_REQUEST_END) {
            set_action(secondary_command_flags);
            reset_input_history(this);
            return;
        }
    }
    if (allow_attack_input || movement_override) {
        if (ON_SURFACE) {
            if (movement_override && window >= 10 && try_high_jump_from_direction())
                return;
            if (try_ground_border_escape())
                return;
            if (try_high_jump_cancel(window, movement_override))
                return;
            if (try_ground_dash(window, movement_override))
                return;
        } else {
            if (try_air_border_escape())
                return;
            int const air_movement_limit =
                (weather == WEATHER_WIND_AND_RAIN) + StandardAirMovementLimit;
            if (try_air_dash_forward(window, movement_override, air_movement_limit, 2))
                return;
            if (try_air_dash_back(window, movement_override, air_movement_limit, 2))
                return;
            if (try_start_flight(window, movement_override, air_movement_limit))
                return;
        }
    }
    if (!allow_attack_input)
        return;
    if (skill_and_card_lock_frames == 0) {
        if (ON_SURFACE) {
            if (((input_bc > 0 && input_bc < 3) ||
                 previous_input.buttons[th105::InputButtonBC] > 0) &&
                can_afford_hand_entry(0)) {
                if (try_use_skill_or_system_card(window))
                    return;
                if (window <= 100 && hand[0].record_id >= FighterSpellCardFirst &&
                    hand[0].record_id <= FighterSpellCardLast && CANCEL_BY_HIT_ALLOWED) {
                    switch (hand[0].record_id) {
                    case UdongeCardCorollaVision:
                        dispatch_spell_card_action(UdongeSpellCorollaVision, window);
                        return;
                    case UdongeCardMindStarmine:
                        dispatch_spell_card_action(UdongeSpellMindStarmine, window);
                        return;
                    case UdongeCardCrownVision:
                        dispatch_spell_card_action(UdongeSpellCrownVision, window);
                        return;
                    case UdongeCardLunaticRedEyes:
                        dispatch_spell_card_action(UdongeSpellLunaticRedEyes, window);
                        return;
                    case UdongeCardDemotivation:
                        dispatch_spell_card_action(UdongeSpellDemotivation, window);
                        return;
                    case UdongeCardDiscarder:
                        dispatch_spell_card_action(UdongeSpellDiscarder, window);
                        return;
                    case UdongeCardGasWeaveBall:
                        dispatch_spell_card_action(UdongeSpellGasWeaveBall, window);
                        return;
                    case UdongeCardKokushiMusouPill:
                        dispatch_spell_card_action(UdongeSpellKokushiMusouPill, window);
                        return;
                    }
                }
            }
            if (spirit >= 200 && CANCEL_BY_HIT_ALLOWED) {
                if (secondary_command_flags & COMMAND_623_C) {
                    if (skill_levels[UdongeLevelUnderSenseBreak] >= 1 &&
                        SKILL_ALLOWED(UdongeSkillUnderSenseBreak + SkillStrong,
                                      skill_cancel_blocked_2))
                        START_SKILL(UdongeSkillUnderSenseBreak + SkillStrong,
                                    skill_cancel_blocked_2);
                    if (skill_levels[UdongeLevelFieldUltraViolet] >= 1 &&
                        SKILL_ALLOWED(UdongeSkillFieldUltraViolet + SkillStrong,
                                      skill_cancel_blocked_2))
                        START_SKILL(UdongeSkillFieldUltraViolet + SkillStrong,
                                    skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(UdongeSkillFieldUltraRed + SkillStrong,
                                      skill_cancel_blocked_2))
                        START_SKILL(UdongeSkillFieldUltraRed + SkillStrong, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_623_B) {
                    if (skill_levels[UdongeLevelUnderSenseBreak] >= 1 &&
                        SKILL_ALLOWED(UdongeSkillUnderSenseBreak, skill_cancel_blocked_2))
                        START_SKILL(UdongeSkillUnderSenseBreak, skill_cancel_blocked_2);
                    if (skill_levels[UdongeLevelFieldUltraViolet] >= 1 &&
                        SKILL_ALLOWED(UdongeSkillFieldUltraViolet, skill_cancel_blocked_2))
                        START_SKILL(UdongeSkillFieldUltraViolet, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(UdongeSkillFieldUltraRed, skill_cancel_blocked_2))
                        START_SKILL(UdongeSkillFieldUltraRed, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_236_C) {
                    if (skill_levels[UdongeLevelMindDropping] >= 1 &&
                        SKILL_ALLOWED(UdongeSkillMindDropping + SkillStrong,
                                      skill_cancel_blocked_0))
                        START_SKILL(UdongeSkillMindDropping + SkillStrong, skill_cancel_blocked_0);
                    if (skill_levels[UdongeLevelMindBending] >= 1 &&
                        SKILL_ALLOWED(UdongeSkillMindBending + SkillStrong, skill_cancel_blocked_0))
                        START_SKILL(UdongeSkillMindBending + SkillStrong, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(UdongeSkillMindExplosion + SkillStrong,
                                      skill_cancel_blocked_0))
                        START_SKILL(UdongeSkillMindExplosion + SkillStrong, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_236_B) {
                    if (skill_levels[UdongeLevelMindDropping] >= 1 &&
                        SKILL_ALLOWED(UdongeSkillMindDropping, skill_cancel_blocked_0))
                        START_SKILL(UdongeSkillMindDropping, skill_cancel_blocked_0);
                    if (skill_levels[UdongeLevelMindBending] >= 1 &&
                        SKILL_ALLOWED(UdongeSkillMindBending, skill_cancel_blocked_0))
                        START_SKILL(UdongeSkillMindBending, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(UdongeSkillMindExplosion, skill_cancel_blocked_0))
                        START_SKILL(UdongeSkillMindExplosion, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[UdongeLevelRippleVision] >= 1 &&
                        SKILL_ALLOWED(UdongeSkillRippleVision + SkillStrong,
                                      skill_cancel_blocked_1))
                        START_SKILL(UdongeSkillRippleVision + SkillStrong, skill_cancel_blocked_1);
                    if (skill_levels[UdongeLevelEyesightCleaning] >= 1 &&
                        SKILL_ALLOWED(UdongeSkillEyesightCleaning + SkillStrong,
                                      skill_cancel_blocked_1))
                        START_SKILL(UdongeSkillEyesightCleaning + SkillStrong,
                                    skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(UdongeSkillIllusionaryBlast + SkillStrong,
                                      skill_cancel_blocked_1))
                        START_SKILL(UdongeSkillIllusionaryBlast + SkillStrong,
                                    skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[UdongeLevelRippleVision] >= 1 &&
                        SKILL_ALLOWED(UdongeSkillRippleVision, skill_cancel_blocked_1))
                        START_SKILL(UdongeSkillRippleVision, skill_cancel_blocked_1);
                    if (skill_levels[UdongeLevelEyesightCleaning] >= 1 &&
                        SKILL_ALLOWED(UdongeSkillEyesightCleaning, skill_cancel_blocked_1))
                        START_SKILL(UdongeSkillEyesightCleaning, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(UdongeSkillIllusionaryBlast, skill_cancel_blocked_1))
                        START_SKILL(UdongeSkillIllusionaryBlast, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_2N2_C) {
                    if (skill_levels[UdongeLevelSlot3Form2] >= 1 &&
                        SKILL_ALLOWED(FighterSkillSlot4First + 11, skill_cancel_blocked_3))
                        START_SKILL(FighterSkillSlot4First + 11, skill_cancel_blocked_3);
                    if (skill_levels[UdongeLevelDisorderEye] >= 1 &&
                        SKILL_ALLOWED(UdongeSkillDisorderEye + SkillStrong, skill_cancel_blocked_3))
                        START_SKILL(UdongeSkillDisorderEye + SkillStrong, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(UdongeSkillDisbeliefAspect + SkillStrong,
                                      skill_cancel_blocked_3))
                        START_SKILL(UdongeSkillDisbeliefAspect + SkillStrong,
                                    skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_2N2_B) {
                    if (skill_levels[UdongeLevelSlot3Form2] >= 1 &&
                        SKILL_ALLOWED(FighterSkillSlot4First + 10, skill_cancel_blocked_3))
                        START_SKILL(FighterSkillSlot4First + 10, skill_cancel_blocked_3);
                    if (skill_levels[UdongeLevelDisorderEye] >= 1 &&
                        SKILL_ALLOWED(UdongeSkillDisorderEye, skill_cancel_blocked_3))
                        START_SKILL(UdongeSkillDisorderEye, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(UdongeSkillDisbeliefAspect, skill_cancel_blocked_3))
                        START_SKILL(UdongeSkillDisbeliefAspect, skill_cancel_blocked_3);
                }
            }
        } else {
            if (((input_bc > 0 && input_bc < 3) ||
                 previous_input.buttons[th105::InputButtonBC] > 0) &&
                can_afford_hand_entry(0) && window <= 100 &&
                hand[0].record_id >= FighterSpellCardFirst &&
                hand[0].record_id <= FighterSpellCardLast && CANCEL_BY_HIT_ALLOWED) {
                switch (hand[0].record_id) {
                case UdongeCardCorollaVision:
                    dispatch_spell_card_action(UdongeSpellCorollaVision + SpellAirborne, window);
                    return;
                case UdongeCardMindStarmine:
                    dispatch_spell_card_action(UdongeSpellMindStarmine + SpellAirborne, window);
                    return;
                case UdongeCardLunaticRedEyes:
                    dispatch_spell_card_action(UdongeSpellLunaticRedEyes + SpellAirborne, window);
                    return;
                }
            }
            if (spirit >= 200 && CANCEL_BY_HIT_ALLOWED) {
                if ((secondary_command_flags & COMMAND_214_C) &&
                    skill_levels[UdongeLevelEyesightCleaning] >= 1 &&
                    SKILL_ALLOWED(UdongeSkillEyesightCleaning + SkillAirborneStrong,
                                  skill_cancel_blocked_1))
                    START_SKILL(UdongeSkillEyesightCleaning + SkillAirborneStrong,
                                skill_cancel_blocked_1);
                if ((secondary_command_flags & COMMAND_214_B) &&
                    skill_levels[UdongeLevelEyesightCleaning] >= 1 &&
                    SKILL_ALLOWED(UdongeSkillEyesightCleaning + SkillAirborne,
                                  skill_cancel_blocked_1))
                    START_SKILL(UdongeSkillEyesightCleaning + SkillAirborne,
                                skill_cancel_blocked_1);
                if ((secondary_command_flags & COMMAND_2N2_C) &&
                    skill_levels[UdongeLevelDisorderEye] >= 1 &&
                    SKILL_ALLOWED(UdongeSkillDisorderEye + SkillAirborneStrong,
                                  skill_cancel_blocked_3))
                    START_SKILL(UdongeSkillDisorderEye + SkillAirborneStrong,
                                skill_cancel_blocked_3);
                if ((secondary_command_flags & COMMAND_2N2_B) &&
                    skill_levels[UdongeLevelDisorderEye] >= 1 &&
                    SKILL_ALLOWED(UdongeSkillDisorderEye + SkillAirborne, skill_cancel_blocked_3))
                    START_SKILL(UdongeSkillDisorderEye + SkillAirborne, skill_cancel_blocked_3);
            }
        }
    }

    if (weather != WEATHER_SPRING_HAZE && ((released_a > 0 && released_a < 3) || input_a == 2 ||
                                           previous_input.buttons[th105::InputButtonA] > 0)) {
        if (ON_SURFACE) {
            if (current_action == FighterGroundDashForward && input_vertical == 0 && FORWARD_HELD &&
                window <= lookup_command_gate_value(FighterDashAttackA))
                START_ACTION(FighterDashAttackA);
            if (CANCEL_BY_HIT_ALLOWED) {
                if (DOWN_HELD && FORWARD_HELD &&
                    window <= lookup_command_gate_value(FighterAttack3A))
                    START_ACTION(FighterAttack3A);
                if (DOWN_HELD && (window <= lookup_command_gate_value(FighterAttack2A) ||
                                  current_action == FighterAttack2A))
                    START_ACTION(FighterAttack2A);
                if (input_vertical == 0 && FORWARD_HELD &&
                    window <= lookup_command_gate_value(FighterAttack6A))
                    START_ACTION(FighterAttack6A);
            }
            if (attack_state.collision_result != 0 &&
                attack_state.collision_result != th105::CollisionReversalContact) {
                if (current_action == FighterAttackAAA) {
                    float parameters[3] = {0.0f, frame_index, 2.0f};
                    spawn_owned_object_via_manager(UdongeObjectMeleeA, position_x, position_y,
                                                   facing, 1, parameters, 3);
                    set_action(FighterAttackAAAA);
                    reset_input_snapshot();
                    opacity = 0;
                    return;
                }
                if (current_action == FighterAttackAA) {
                    float parameters[3] = {0.0f, frame_index, 1.0f};
                    spawn_owned_object_via_manager(UdongeObjectMeleeA, position_x, position_y,
                                                   facing, 1, parameters, 3);
                    set_action(FighterAttackAAA);
                    reset_input_snapshot();
                    opacity = 0;
                    return;
                }
                if (current_action == FighterAttackA)
                    START_ACTION(FighterAttackAA);
            }
            float const delta = position_x - attack_state.opponent->position_x;
            float const distance = std::fabs(delta);
            if (distance > 90.0f && window <= lookup_command_gate_value(FighterAttackFarA) &&
                CANCEL_BY_HIT_ALLOWED)
                START_ACTION(FighterAttackFarA);
            if (window <= lookup_command_gate_value(FighterAttackA) && CANCEL_BY_HIT_ALLOWED)
                START_ACTION(FighterAttackA);
        } else {
            if (CANCEL_BY_HIT_ALLOWED) {
                if ((input_vertical < 0 || previous_input.vertical < 0) && input_horizontal == 0 &&
                    window <= lookup_command_gate_value(FighterAirAttack8A))
                    START_ACTION(FighterAirAttack8A);
                if (DOWN_HELD && FORWARD_HELD &&
                    window <= lookup_command_gate_value(FighterAirAttack2A))
                    START_ACTION(FighterAirAttack2A);
                if (DOWN_HELD && window <= lookup_command_gate_value(FighterAirAttack2A))
                    START_ACTION(FighterAirAttack2A);
                if (input_vertical == 0 && FORWARD_HELD &&
                    window <= lookup_command_gate_value(FighterAirAttack6A))
                    START_ACTION(FighterAirAttack6A);
                if (window <= lookup_command_gate_value(FighterAirAttackA) && CANCEL_BY_HIT_ALLOWED)
                    START_ACTION(FighterAirAttackA);
            }
        }
    }
    if ((released_b > 0 && released_b < 3) || input_b == 2 ||
        previous_input.buttons[th105::InputButtonB] > 0) {
        if (ON_SURFACE) {
            if (current_action == FighterGroundDashForward && weather != WEATHER_SPRING_HAZE &&
                input_vertical == 0 && FORWARD_HELD)
                START_ACTION(FighterDashShotB);
            if (CANCEL_BY_HIT_ALLOWED) {
                if (DOWN_HELD && FORWARD_HELD && spirit >= 200 &&
                    window <= lookup_command_gate_value(FighterShot2B))
                    START_ACTION(FighterShot2B);
                if (DOWN_HELD && spirit >= 200 &&
                    window <= lookup_command_gate_value(FighterShot2B))
                    START_ACTION(FighterShot2B);
                if (input_vertical == 0 && FORWARD_HELD) {
                    if (spirit < 200)
                        goto group6fc;
                    if (window <= lookup_command_gate_value(FighterShot6B))
                        START_ACTION(FighterShot6B);
                }
                if (spirit >= 200 && window <= lookup_command_gate_value(FighterShotB) &&
                    CANCEL_BY_HIT_ALLOWED)
                    START_ACTION(FighterShotB);
            }
        } else {
            if (CANCEL_BY_HIT_ALLOWED) {
                if (DOWN_HELD) {
                    if (spirit < 200)
                        goto group6fc;
                    if (window <= lookup_command_gate_value(FighterAirShot2B))
                        START_ACTION(FighterAirShot2B);
                }
                if (spirit >= 200 && window <= lookup_command_gate_value(FighterAirShotB) &&
                    CANCEL_BY_HIT_ALLOWED)
                    START_ACTION(FighterAirShotB);
            }
        }
    }
group6fc:
    if ((released_c > 0 && released_c < 3) || input_c == 2 ||
        previous_input.buttons[th105::InputButtonC] > 0) {
        if (ON_SURFACE) {
            if (current_action == FighterGroundDashForward && weather != WEATHER_SPRING_HAZE &&
                input_vertical == 0 && FORWARD_HELD)
                START_ACTION(FighterDashShotC);
            if (!CANCEL_BY_HIT_ALLOWED)
                return;
            if (DOWN_HELD && FORWARD_HELD && spirit >= 200 &&
                window <= lookup_command_gate_value(FighterShot2C))
                START_ACTION(FighterShot2C);
            if (DOWN_HELD && spirit >= 200 && window <= lookup_command_gate_value(FighterShot2C))
                START_ACTION(FighterShot2C);
            if (input_vertical == 0 && FORWARD_HELD) {
                if (spirit < 200)
                    return;
                if (window <= lookup_command_gate_value(FighterShot6C))
                    START_ACTION(FighterShot6C);
            }
            if (spirit >= 200 && window <= lookup_command_gate_value(FighterShotC) &&
                CANCEL_BY_HIT_ALLOWED)
                START_ACTION(FighterShotC);
        } else {
            if (CANCEL_BY_HIT_ALLOWED) {
                if (input_vertical <= 0) {
                    if (FORWARD_HELD && spirit >= 200 &&
                        window <= lookup_command_gate_value(FighterAirShot6C))
                        START_ACTION(FighterAirShot6C);
                    if (input_vertical <= 0)
                        goto fallback_air_shot_c;
                }
                if (spirit < 200)
                    return;
                if (window <= lookup_command_gate_value(FighterAirShot2C))
                    START_ACTION(FighterAirShot2C);
            }
        fallback_air_shot_c:
            if (spirit >= 200 && window <= lookup_command_gate_value(FighterAirShotC) &&
                CANCEL_BY_HIT_ALLOWED)
                START_ACTION(FighterAirShotC);
        }
    }
}
