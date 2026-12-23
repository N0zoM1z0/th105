#include "input/InputButtonIndex.hpp"
#include "characters/patchouli/PatchouliInputPolicy.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/Collision.hpp"
#include <cmath>
#include "characters/RosterFighters.hpp"
#include "characters/patchouli/PatchouliActions.hpp"
#include "characters/InputPolicyMacros.hpp"

using namespace th105;
namespace th105 {
#define BACKWARD (input_horizontal * facing < 0 || previous_input.horizontal * facing < 0)
} // namespace th105

void Patchouli::dispatch_input()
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
                    case PatchouliCardStElmoPillar:
                        dispatch_spell_card_action(PatchouliSpellStElmoPillar, window);
                        return;
                    case PatchouliCardNoachianDeluge:
                        dispatch_spell_card_action(PatchouliSpellNoachianDeluge, window);
                        return;
                    case PatchouliCardElementalHarvester:
                        dispatch_spell_card_action(PatchouliSpellElementalHarvester, window);
                        return;
                    case PatchouliCardRoyalFlare:
                        dispatch_spell_card_action(PatchouliSpellRoyalFlare, window);
                        return;
                    case PatchouliCardSilentSelene:
                        dispatch_spell_card_action(PatchouliSpellSilentSelene, window);
                        return;
                    case ELEMENT_ORB_CARD:
                        dispatch_spell_card_action(CAST_ELEMENT_ORBS, window);
                        return;
                    case PatchouliCardJellyfishPrincess:
                        dispatch_spell_card_action(PatchouliSpellJellyfishPrincess, window);
                        return;
                    case PatchouliCardSatelliteHimawari:
                        dispatch_spell_card_action(PatchouliSpellSatelliteHimawari, window);
                        return;
                    case PatchouliCardPhotosynthesis:
                        dispatch_spell_card_action(PatchouliSpellPhotosynthesis, window);
                        return;
                    }
                }
            }
            if (spirit >= 200 && CANCEL_BY_HIT_ALLOWED) {
                if (secondary_command_flags & COMMAND_623_C) {
                    if (skill_levels[PatchouliLevelFlashOfSpring] >= 1 &&
                        SKILL_ALLOWED(PatchouliSkillFlashOfSpring + SkillStrong,
                                      skill_cancel_blocked_2))
                        START_SKILL(PatchouliSkillFlashOfSpring + SkillStrong,
                                    skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(PatchouliSkillSpringWind + SkillStrong,
                                      skill_cancel_blocked_2))
                        START_SKILL(PatchouliSkillSpringWind + SkillStrong, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_623_B) {
                    if (skill_levels[PatchouliLevelFlashOfSpring] >= 1 &&
                        SKILL_ALLOWED(PatchouliSkillFlashOfSpring, skill_cancel_blocked_2))
                        START_SKILL(PatchouliSkillFlashOfSpring, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(PatchouliSkillSpringWind, skill_cancel_blocked_2))
                        START_SKILL(PatchouliSkillSpringWind, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_421_C) {
                    if (skill_levels[PatchouliLevelEmeraldCity] >= 1 &&
                        SKILL_ALLOWED(PatchouliSkillEmeraldCity, skill_cancel_blocked_4))
                        START_SKILL(PatchouliSkillEmeraldCity, skill_cancel_blocked_4);
                    if (SKILL_ALLOWED(PatchouliSkillDoyouSpear + SkillStrong,
                                      skill_cancel_blocked_4))
                        START_SKILL(PatchouliSkillDoyouSpear + SkillStrong, skill_cancel_blocked_4);
                }
                if (secondary_command_flags & COMMAND_421_B) {
                    if (skill_levels[PatchouliLevelEmeraldCity] >= 1 &&
                        SKILL_ALLOWED(PatchouliSkillEmeraldCity, skill_cancel_blocked_4))
                        START_SKILL(PatchouliSkillEmeraldCity, skill_cancel_blocked_4);
                    if (SKILL_ALLOWED(PatchouliSkillDoyouSpear, skill_cancel_blocked_4))
                        START_SKILL(PatchouliSkillDoyouSpear, skill_cancel_blocked_4);
                }
                if (secondary_command_flags & COMMAND_236_C) {
                    if (skill_levels[PatchouliLevelSummerFlame] >= 1 &&
                        SKILL_ALLOWED(PatchouliSkillSummerFlame + SkillStrong,
                                      skill_cancel_blocked_0))
                        START_SKILL(PatchouliSkillSummerFlame + SkillStrong,
                                    skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(PatchouliSkillSummerRed + SkillStrong,
                                      skill_cancel_blocked_0))
                        START_SKILL(PatchouliSkillSummerRed + SkillStrong, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_236_B) {
                    if (skill_levels[PatchouliLevelSummerFlame] >= 1 &&
                        SKILL_ALLOWED(PatchouliSkillSummerFlame, skill_cancel_blocked_0))
                        START_SKILL(PatchouliSkillSummerFlame, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(PatchouliSkillSummerRed, skill_cancel_blocked_0))
                        START_SKILL(PatchouliSkillSummerRed, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[PatchouliLevelSlot3Form2] >= 1 &&
                        SKILL_ALLOWED(FighterSkillSlot4First + 11, skill_cancel_blocked_3))
                        START_SKILL(FighterSkillSlot4First + 11, skill_cancel_blocked_3);
                    if (skill_levels[PatchouliLevelAutumnBlade] >= 1 &&
                        SKILL_ALLOWED(PatchouliSkillAutumnBlade + SkillStrong,
                                      skill_cancel_blocked_3))
                        START_SKILL(PatchouliSkillAutumnBlade + SkillStrong,
                                    skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(PatchouliSkillAutumnEdge + SkillStrong,
                                      skill_cancel_blocked_3))
                        START_SKILL(PatchouliSkillAutumnEdge + SkillStrong, skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[PatchouliLevelSlot3Form2] >= 1 &&
                        SKILL_ALLOWED(FighterSkillSlot4First + 10, skill_cancel_blocked_3))
                        START_SKILL(FighterSkillSlot4First + 10, skill_cancel_blocked_3);
                    if (skill_levels[PatchouliLevelAutumnBlade] >= 1 &&
                        SKILL_ALLOWED(PatchouliSkillAutumnBlade, skill_cancel_blocked_3))
                        START_SKILL(PatchouliSkillAutumnBlade, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(PatchouliSkillAutumnEdge, skill_cancel_blocked_3))
                        START_SKILL(PatchouliSkillAutumnEdge, skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_2N2_C) {
                    if (skill_levels[PatchouliLevelCondensedBubble] >= 1 &&
                        SKILL_ALLOWED(PatchouliSkillCondensedBubble + SkillStrong,
                                      skill_cancel_blocked_1))
                        START_SKILL(PatchouliSkillCondensedBubble + SkillStrong,
                                    skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(PatchouliSkillWinterElement + SkillStrong,
                                      skill_cancel_blocked_1))
                        START_SKILL(PatchouliSkillWinterElement + SkillStrong,
                                    skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_2N2_B) {
                    if (skill_levels[PatchouliLevelCondensedBubble] >= 1 &&
                        SKILL_ALLOWED(PatchouliSkillCondensedBubble, skill_cancel_blocked_1))
                        START_SKILL(PatchouliSkillCondensedBubble, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(PatchouliSkillWinterElement, skill_cancel_blocked_1))
                        START_SKILL(PatchouliSkillWinterElement, skill_cancel_blocked_1);
                }
            }
        } else {
            if (((input_bc > 0 && input_bc < 3) ||
                 previous_input.buttons[th105::InputButtonBC] > 0) &&
                can_afford_hand_entry(0) && window <= 100 &&
                hand[0].record_id >= FighterSpellCardFirst &&
                hand[0].record_id <= FighterSpellCardLast && CANCEL_BY_HIT_ALLOWED &&
                hand[0].record_id == PatchouliCardNoachianDeluge) {
                dispatch_spell_card_action(PatchouliSpellNoachianDeluge + SpellAirborne, window);
                return;
            }
            if (spirit >= 200 && CANCEL_BY_HIT_ALLOWED) {
                if ((secondary_command_flags & COMMAND_236_C) &&
                    skill_levels[PatchouliLevelSummerFlame] == 0 &&
                    skill_levels[PatchouliLevelSlot0Form2] == 0 &&
                    SKILL_ALLOWED(PatchouliSkillSummerRed + SkillAirborneStrong,
                                  skill_cancel_blocked_0))
                    START_SKILL(PatchouliSkillSummerRed + SkillAirborneStrong,
                                skill_cancel_blocked_0);
                if ((secondary_command_flags & COMMAND_236_B) &&
                    skill_levels[PatchouliLevelSummerFlame] == 0 &&
                    skill_levels[PatchouliLevelSlot0Form2] == 0 &&
                    SKILL_ALLOWED(PatchouliSkillSummerRed + SkillAirborne, skill_cancel_blocked_0))
                    START_SKILL(PatchouliSkillSummerRed + SkillAirborne, skill_cancel_blocked_0);
                if ((secondary_command_flags & COMMAND_214_C) &&
                    skill_levels[PatchouliLevelAutumnBlade] >= 1 &&
                    SKILL_ALLOWED(PatchouliSkillAutumnBlade + SkillAirborneStrong,
                                  skill_cancel_blocked_3))
                    START_SKILL(PatchouliSkillAutumnBlade + SkillAirborneStrong,
                                skill_cancel_blocked_3);
                if ((secondary_command_flags & COMMAND_214_B) &&
                    skill_levels[PatchouliLevelAutumnBlade] >= 1 &&
                    SKILL_ALLOWED(PatchouliSkillAutumnBlade + SkillAirborne,
                                  skill_cancel_blocked_3))
                    START_SKILL(PatchouliSkillAutumnBlade + SkillAirborne, skill_cancel_blocked_3);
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
                if (DOWN_HELD && window <= lookup_command_gate_value(FighterAttack2A))
                    START_ACTION(FighterAttack2A);
                if (input_vertical == 0 && FORWARD_HELD &&
                    window <= lookup_command_gate_value(FighterAttack6A))
                    START_ACTION(FighterAttack6A);
            }
            if (attack_state.collision_result != 0 &&
                attack_state.collision_result != th105::CollisionReversalContact) {
                if (current_action == FighterAttackAA)
                    START_ACTION(FighterAttackAAA);
                if (current_action == FighterAttackA)
                    START_ACTION(FighterAttackAA);
            }
            float const delta = position_x - attack_state.opponent->position_x;
            float const distance = std::fabs(delta);
            if (distance > 120.0 && window <= lookup_command_gate_value(FighterAttackFarA) &&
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
                if (input_vertical == 0) {
                    if (BACKWARD && spirit >= 200 &&
                        window <= lookup_command_gate_value(FighterShot4B))
                        START_ACTION(FighterShot4B);
                    if (input_vertical == 0 && FORWARD_HELD) {
                        if (spirit < 200)
                            goto shot_c_inputs;
                        if (window <= lookup_command_gate_value(FighterShot6B))
                            START_ACTION(FighterShot6B);
                    }
                }
                if (spirit >= 200 && window <= lookup_command_gate_value(FighterShotB) &&
                    CANCEL_BY_HIT_ALLOWED)
                    START_ACTION(FighterShotB);
            }
        } else {
            if (CANCEL_BY_HIT_ALLOWED) {
                if (DOWN_HELD && spirit >= 200 &&
                    window <= lookup_command_gate_value(FighterAirShot2B))
                    START_ACTION(FighterAirShot2B);
                if (input_vertical == 0 && BACKWARD) {
                    if (spirit < 200)
                        goto shot_c_inputs;
                    if (window <= lookup_command_gate_value(FighterAirShot4B))
                        START_ACTION(FighterAirShot4B);
                }
                if (spirit >= 200 && window <= lookup_command_gate_value(FighterAirShotB) &&
                    CANCEL_BY_HIT_ALLOWED)
                    START_ACTION(FighterAirShotB);
            }
        }
    }
shot_c_inputs:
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

namespace th105 {
#undef BACKWARD
}
