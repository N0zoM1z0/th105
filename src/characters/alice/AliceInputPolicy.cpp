#include "input/InputButtonIndex.hpp"
#include "battle/spell/Spell.hpp"
#include "characters/alice/AliceInputPolicy.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/Collision.hpp"
#include <cmath>
#include "characters/RosterFighters.hpp"
#include "characters/alice/AliceActions.hpp"
#include "characters/InputPolicyMacros.hpp"

using namespace th105;
void Alice::dispatch_input()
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
                    case AliceCardArtfulSacrifice:
                        dispatch_spell_card_action(AliceSpellArtfulSacrifice, window);
                        return;
                    case AliceCardLittleLegion:
                        dispatch_spell_card_action(AliceSpellLittleLegion, window);
                        return;
                    case AliceCardShanghaiDoll:
                        dispatch_spell_card_action(AliceSpellShanghaiDoll, window);
                        return;
                    case AliceCardReturnInanimateness:
                        dispatch_spell_card_action(AliceSpellReturnInanimateness, window);
                        return;
                    case AliceCardDollsWar:
                        dispatch_spell_card_action(AliceSpellDollsWar, window);
                        return;
                    case AliceCardHouraiDoll:
                        dispatch_spell_card_action(AliceSpellHouraiDoll, window);
                        return;
                    case AliceCardSeekerDolls:
                        dispatch_spell_card_action(AliceSpellSeekerDolls, window);
                        return;
                    case AliceCardHollandDoll:
                        dispatch_spell_card_action(AliceSpellHollandDoll, window);
                        return;
                    case AliceCardFutureBunraku:
                        dispatch_spell_card_action(AliceSpellFutureBunraku, window);
                        return;
                    case AliceCardTripWire:
                        dispatch_spell_card_action(SPELL_COMMAND_PLACED_DOLLS, window);
                        return;
                    }
                }
            }
            if (spirit >= 200 && CANCEL_BY_HIT_ALLOWED) {
                if (secondary_command_flags & COMMAND_623_C) {
                    if (skill_levels[AliceLevelOoedoKarakuriDoll] >= 1 &&
                        SKILL_ALLOWED(AliceSkillOoedoKarakuriDoll + SkillStrong,
                                      skill_cancel_blocked_1))
                        START_SKILL(AliceSkillOoedoKarakuriDoll + SkillStrong,
                                    skill_cancel_blocked_1);
                    if (skill_levels[AliceLevelNingyouKasou] >= 1 &&
                        SKILL_ALLOWED(AliceSkillNingyouKasou + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL(AliceSkillNingyouKasou + SkillStrong, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(AliceSkillNingyouMusou + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL(AliceSkillNingyouMusou + SkillStrong, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_623_B) {
                    if (skill_levels[AliceLevelOoedoKarakuriDoll] >= 1 &&
                        SKILL_ALLOWED(AliceSkillOoedoKarakuriDoll, skill_cancel_blocked_1))
                        START_SKILL(AliceSkillOoedoKarakuriDoll, skill_cancel_blocked_1);
                    if (skill_levels[AliceLevelNingyouKasou] >= 1 &&
                        SKILL_ALLOWED(AliceSkillNingyouKasou, skill_cancel_blocked_1))
                        START_SKILL(AliceSkillNingyouKasou, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(AliceSkillNingyouMusou, skill_cancel_blocked_1))
                        START_SKILL(AliceSkillNingyouMusou, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_236_C) {
                    if (skill_levels[AliceLevelNingyouKisou] >= 1 &&
                        SKILL_ALLOWED(AliceSkillNingyouKisou + SkillStrong, skill_cancel_blocked_0))
                        START_SKILL(AliceSkillNingyouKisou + SkillStrong, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(AliceSkillNingyouSousou + SkillStrong,
                                      skill_cancel_blocked_0))
                        START_SKILL(AliceSkillNingyouSousou + SkillStrong, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_236_B) {
                    if (skill_levels[AliceLevelNingyouKisou] >= 1 &&
                        SKILL_ALLOWED(AliceSkillNingyouKisou, skill_cancel_blocked_0))
                        START_SKILL(AliceSkillNingyouKisou, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(AliceSkillNingyouSousou, skill_cancel_blocked_0))
                        START_SKILL(AliceSkillNingyouSousou, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[AliceLevelNingyouSensou] >= 1 &&
                        SKILL_ALLOWED(AliceSkillNingyouSensou + SkillStrong,
                                      skill_cancel_blocked_2))
                        START_SKILL(AliceSkillNingyouSensou + SkillStrong, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(AliceSkillNingyouOkisou + SkillStrong,
                                      skill_cancel_blocked_2))
                        START_SKILL(AliceSkillNingyouOkisou + SkillStrong, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[AliceLevelNingyouSensou] >= 1 &&
                        SKILL_ALLOWED(AliceSkillNingyouSensou, skill_cancel_blocked_2))
                        START_SKILL(AliceSkillNingyouSensou, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(AliceSkillNingyouOkisou, skill_cancel_blocked_2))
                        START_SKILL(AliceSkillNingyouOkisou, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_2N2_B) {
                    if (doll_counters[PLACED_DOLL_COUNT] >= 1 &&
                        skill_levels[AliceLevelSeekerWire] >= 1 &&
                        SKILL_ALLOWED(FIRE_DOLL_CHAIN, skill_cancel_blocked_3))
                        START_SKILL(FIRE_DOLL_CHAIN, skill_cancel_blocked_3);
                    if (skill_levels[AliceLevelNingyouSp] >= 1 &&
                        SKILL_ALLOWED(COMMAND_ALL_ORBIT_DOLLS, skill_cancel_blocked_3) &&
                        doll_counters[ORBIT_DOLL_COUNT] >= 3)
                        START_SKILL(COMMAND_ALL_ORBIT_DOLLS, skill_cancel_blocked_3);
                    if (skill_levels[AliceLevelNingyouSp] >= 1 &&
                        SKILL_ALLOWED(SUMMON_ORBIT_DOLL, skill_cancel_blocked_3) &&
                        doll_counters[ORBIT_DOLL_COUNT] <= 2)
                        START_SKILL(SUMMON_ORBIT_DOLL, skill_cancel_blocked_3);
                    if (doll_counters[PLACED_DOLL_COUNT] >= 1 &&
                        SKILL_ALLOWED(COMMAND_PLACED_DOLLS, skill_cancel_blocked_3))
                        START_SKILL(COMMAND_PLACED_DOLLS, skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_2N2_C) {
                    reset_input_history(this);
                    if (window >= 10)
                        combo_modifiers |= 8;
                    if (doll_counters[PLACED_DOLL_COUNT] >= 1 &&
                        skill_levels[AliceLevelSeekerWire] >= 1 &&
                        SKILL_ALLOWED(FIRE_DOLL_CHAIN, skill_cancel_blocked_3))
                        START_SKILL(FIRE_DOLL_CHAIN, skill_cancel_blocked_3);
                    if (skill_levels[AliceLevelNingyouSp] >= 1 &&
                        SKILL_ALLOWED(COMMAND_ONE_ORBIT_DOLL, skill_cancel_blocked_3) &&
                        doll_counters[ORBIT_DOLL_COUNT] >= 1)
                        START_SKILL(COMMAND_ONE_ORBIT_DOLL, skill_cancel_blocked_3);
                    if (skill_levels[AliceLevelNingyouSp] >= 1 &&
                        SKILL_ALLOWED(SUMMON_ORBIT_DOLL, skill_cancel_blocked_3) &&
                        doll_counters[ORBIT_DOLL_COUNT] == 0)
                        START_SKILL(SUMMON_ORBIT_DOLL, skill_cancel_blocked_3);
                    if (doll_counters[PLACED_DOLL_COUNT] >= 1 &&
                        SKILL_ALLOWED(COMMAND_PLACED_DOLLS, skill_cancel_blocked_3))
                        START_SKILL(COMMAND_PLACED_DOLLS, skill_cancel_blocked_3);
                }
            }
        } else {
            if ((input_bc > 0 && input_bc < 3) || previous_input.buttons[th105::InputButtonBC] > 0)
                can_afford_hand_entry(0);
            if (spirit >= 200 && CANCEL_BY_HIT_ALLOWED) {
                if ((secondary_command_flags & COMMAND_623_C) &&
                    skill_levels[AliceLevelNingyouMusou] >= 2 &&
                    skill_levels[AliceLevelNingyouKasou] == 0 &&
                    skill_levels[AliceLevelOoedoKarakuriDoll] == 0 &&
                    SKILL_ALLOWED(AliceSkillNingyouMusou + SkillAirborneStrong,
                                  skill_cancel_blocked_1))
                    START_SKILL(AliceSkillNingyouMusou + SkillAirborneStrong,
                                skill_cancel_blocked_1);
                if ((secondary_command_flags & COMMAND_623_B) &&
                    skill_levels[AliceLevelNingyouMusou] >= 2 &&
                    skill_levels[AliceLevelNingyouKasou] == 0 &&
                    skill_levels[AliceLevelOoedoKarakuriDoll] == 0 &&
                    SKILL_ALLOWED(AliceSkillNingyouMusou + SkillAirborne, skill_cancel_blocked_1))
                    START_SKILL(AliceSkillNingyouMusou + SkillAirborne, skill_cancel_blocked_1);
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[AliceLevelNingyouSensou] >= 1 &&
                        SKILL_ALLOWED(AliceSkillNingyouSensou + SkillAirborneStrong,
                                      skill_cancel_blocked_2))
                        START_SKILL(AliceSkillNingyouSensou + SkillAirborneStrong,
                                    skill_cancel_blocked_2);
                    if (skill_levels[AliceLevelNingyouSensou] == 0 &&
                        skill_levels[AliceLevelSlot2Form2] == 0 &&
                        SKILL_ALLOWED(AliceSkillNingyouSensou + SkillStrong,
                                      skill_cancel_blocked_2))
                        START_SKILL(AliceSkillNingyouOkisou + SkillAirborneStrong,
                                    skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[AliceLevelNingyouSensou] >= 1 &&
                        SKILL_ALLOWED(AliceSkillNingyouSensou + SkillAirborne,
                                      skill_cancel_blocked_2))
                        START_SKILL(AliceSkillNingyouSensou + SkillAirborne,
                                    skill_cancel_blocked_2);
                    if (skill_levels[AliceLevelNingyouSensou] == 0 &&
                        skill_levels[AliceLevelSlot2Form2] == 0 &&
                        SKILL_ALLOWED(AliceSkillNingyouSensou, skill_cancel_blocked_2))
                        START_SKILL(AliceSkillNingyouOkisou + SkillAirborne,
                                    skill_cancel_blocked_2);
                }
                if ((secondary_command_flags & COMMAND_236_C) &&
                    skill_levels[AliceLevelNingyouKisou] >= 1 &&
                    SKILL_ALLOWED(AliceSkillNingyouKisou + SkillAirborneStrong,
                                  skill_cancel_blocked_0))
                    START_SKILL(AliceSkillNingyouKisou + SkillAirborneStrong,
                                skill_cancel_blocked_0);
                if ((secondary_command_flags & COMMAND_236_B) &&
                    skill_levels[AliceLevelNingyouKisou] >= 1 &&
                    SKILL_ALLOWED(AliceSkillNingyouKisou + SkillAirborne, skill_cancel_blocked_0))
                    START_SKILL(AliceSkillNingyouKisou + SkillAirborne, skill_cancel_blocked_0);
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
                if (current_action == FighterAttackAAA)
                    START_ACTION(FighterAttackAAAA);
                if (current_action == FighterAttackAA)
                    START_ACTION(FighterAttackAAA);
                if (current_action == FighterAttackA)
                    START_ACTION(FighterAttackAA);
            }
            float const delta = position_x - attack_state.opponent->position_x;
            float const distance = std::fabs(delta);
            if (distance > 140.0f && window <= lookup_command_gate_value(FighterAttackFarA) &&
                CANCEL_BY_HIT_ALLOWED)
                START_ACTION(FighterAttackFarA);
            if (window <= lookup_command_gate_value(FighterAttackA) && CANCEL_BY_HIT_ALLOWED)
                START_ACTION(FighterAttackA);
        } else {
            if (CANCEL_BY_HIT_ALLOWED) {
                if ((input_vertical < 0 || previous_input.vertical < 0) && input_horizontal == 0 &&
                    window <= lookup_command_gate_value(FighterAirAttack8A))
                    START_ACTION(FighterAirAttack8A);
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
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) == 1) {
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
            if (!CANCEL_BY_HIT_ALLOWED)
                return;
            if (DOWN_HELD && spirit >= 200 && window <= lookup_command_gate_value(FighterAirShot2C))
                START_ACTION(FighterAirShot2C);
            if (input_vertical == 0 && FORWARD_HELD) {
                if (spirit < 200)
                    return;
                if (window <= lookup_command_gate_value(FighterAirShot6C))
                    START_ACTION(FighterAirShot6C);
            }
            if (spirit >= 200 && window <= lookup_command_gate_value(FighterAirShotC) &&
                CANCEL_BY_HIT_ALLOWED)
                START_ACTION(FighterAirShotC);
        }
    }
}
