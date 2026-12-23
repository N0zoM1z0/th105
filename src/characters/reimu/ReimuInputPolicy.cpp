#include "input/InputButtonIndex.hpp"
#include "battle/spell/Spell.hpp"
#include "characters/reimu/ReimuInputPolicy.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/Collision.hpp"
#include <cmath>
#include "characters/RosterFighters.hpp"
#include "characters/reimu/ReimuActions.hpp"
#include "characters/InputPolicyMacros.hpp"

using namespace th105;
void Reimu::dispatch_input()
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
                    reset_input_history(this);
                    switch (hand[0].record_id) {
                    case ReimuCardMusouMyouju:
                        dispatch_spell_card_action(ReimuSpellMusouMyouju, window);
                        return;
                    case ReimuCardMusouFuuin:
                        dispatch_spell_card_action(ReimuSpellMusouFuuin, window);
                        return;
                    case ReimuCardHappouKibakujin:
                        dispatch_spell_card_action(ReimuSpellHappouKibakujin, window);
                        return;
                    case ReimuCardMeijuAntou:
                        dispatch_spell_card_action(ReimuSpellMeijuAntou, window);
                        return;
                    case ReimuCardOnmyouHougyoku:
                        dispatch_spell_card_action(ReimuSpellOnmyouHougyoku, window);
                        return;
                    case ReimuCardOnmyouKishinGyoku:
                        dispatch_spell_card_action(ReimuSpellOnmyouKishinGyoku, window);
                        return;
                    case ReimuCardTenhaFuujinkyaku:
                        dispatch_spell_card_action(ReimuSpellTenhaFuujinkyaku, window);
                        return;
                    case ReimuCardMusouTensei:
                        dispatch_spell_card_action(BEGIN_SEVEN_ORB_SPELL, window);
                        return;
                    }
                }
            }
            if (spirit >= 200 && CANCEL_BY_HIT_ALLOWED) {
                if (secondary_command_flags & COMMAND_421_C) {
                    if (skill_levels[ReimuLevelSetsunaAkuuketsu] >= 1 &&
                        SKILL_ALLOWED(ReimuSkillSetsunaAkuuketsu, skill_cancel_blocked_2))
                        START_SKILL(ReimuSkillSetsunaAkuuketsu, skill_cancel_blocked_2);
                    if (skill_levels[ReimuLevelFuumaAkuuketsu] >= 1 &&
                        SKILL_ALLOWED(ReimuSkillFuumaAkuuketsu + SkillStrong,
                                      skill_cancel_blocked_2))
                        START_SKILL(ReimuSkillFuumaAkuuketsu + SkillStrong, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(ReimuSkillAkuuketsu + SkillStrong, skill_cancel_blocked_2))
                        START_SKILL(ReimuSkillAkuuketsu + SkillStrong, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_421_B) {
                    if (skill_levels[ReimuLevelSetsunaAkuuketsu] >= 1 &&
                        SKILL_ALLOWED(ReimuSkillSetsunaAkuuketsu, skill_cancel_blocked_2))
                        START_SKILL(ReimuSkillSetsunaAkuuketsu, skill_cancel_blocked_2);
                    if (skill_levels[ReimuLevelFuumaAkuuketsu] >= 1 &&
                        SKILL_ALLOWED(ReimuSkillFuumaAkuuketsu, skill_cancel_blocked_2))
                        START_SKILL(ReimuSkillFuumaAkuuketsu, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(ReimuSkillAkuuketsu, skill_cancel_blocked_2))
                        START_SKILL(ReimuSkillAkuuketsu, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_623_C) {
                    if (skill_levels[ReimuLevelShouchiShoutenkyaku] >= 1 &&
                        SKILL_ALLOWED(ReimuSkillShouchiShoutenkyaku + SkillStrong,
                                      skill_cancel_blocked_3))
                        START_SKILL(ReimuSkillShouchiShoutenkyaku + SkillStrong,
                                    skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(ReimuSkillShoutenkyaku + SkillStrong, skill_cancel_blocked_3))
                        START_SKILL(ReimuSkillShoutenkyaku + SkillStrong, skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_623_B) {
                    if (skill_levels[ReimuLevelShouchiShoutenkyaku] >= 1 &&
                        SKILL_ALLOWED(ReimuSkillShouchiShoutenkyaku, skill_cancel_blocked_3))
                        START_SKILL(ReimuSkillShouchiShoutenkyaku, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(ReimuSkillShoutenkyaku, skill_cancel_blocked_3))
                        START_SKILL(ReimuSkillShoutenkyaku, skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[ReimuLevelJoochijin] >= 1 &&
                        SKILL_ALLOWED(ReimuSkillJoochijin + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL(ReimuSkillJoochijin + SkillStrong, skill_cancel_blocked_1);
                    if (skill_levels[ReimuLevelKeibakujin] >= 1 &&
                        SKILL_ALLOWED(ReimuSkillKeibakujin + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL(ReimuSkillKeibakujin + SkillStrong, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(ReimuSkillKeiseijin + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL(ReimuSkillKeiseijin + SkillStrong, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[ReimuLevelJoochijin] >= 1 &&
                        SKILL_ALLOWED(ReimuSkillJoochijin, skill_cancel_blocked_1))
                        START_SKILL(ReimuSkillJoochijin, skill_cancel_blocked_1);
                    if (skill_levels[ReimuLevelKeibakujin] >= 1 &&
                        SKILL_ALLOWED(ReimuSkillKeibakujin, skill_cancel_blocked_1))
                        START_SKILL(ReimuSkillKeibakujin, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(ReimuSkillKeiseijin, skill_cancel_blocked_1))
                        START_SKILL(ReimuSkillKeiseijin, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_236_C) {
                    if (skill_levels[ReimuLevelSpreadAmulet] >= 1 &&
                        SKILL_ALLOWED(ReimuSkillSpreadAmulet + SkillStrong, skill_cancel_blocked_0))
                        START_SKILL(ReimuSkillSpreadAmulet + SkillStrong, skill_cancel_blocked_0);
                    if (skill_levels[ReimuLevelYoukaiBuster] >= 1 &&
                        SKILL_ALLOWED(ReimuSkillYoukaiBuster + SkillStrong, skill_cancel_blocked_0))
                        START_SKILL(ReimuSkillYoukaiBuster + SkillStrong, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(ReimuSkillHakureiAmulet, skill_cancel_blocked_0))
                        START_SKILL(ReimuSkillHakureiAmulet + SkillStrong, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_236_B) {
                    if (skill_levels[ReimuLevelSpreadAmulet] >= 1 &&
                        SKILL_ALLOWED(ReimuSkillSpreadAmulet, skill_cancel_blocked_0))
                        START_SKILL(ReimuSkillSpreadAmulet, skill_cancel_blocked_0);
                    if (skill_levels[ReimuLevelYoukaiBuster] >= 1 &&
                        SKILL_ALLOWED(ReimuSkillYoukaiBuster, skill_cancel_blocked_0))
                        START_SKILL(ReimuSkillYoukaiBuster, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(ReimuSkillHakureiAmulet, skill_cancel_blocked_0))
                        START_SKILL(ReimuSkillHakureiAmulet, skill_cancel_blocked_0);
                }
            }
        } else {
            if (((input_bc > 0 && input_bc < 3) ||
                 previous_input.buttons[th105::InputButtonBC] > 0) &&
                can_afford_hand_entry(0) && window <= 100 &&
                hand[0].record_id >= FighterSpellCardFirst &&
                hand[0].record_id <= FighterSpellCardLast && CANCEL_BY_HIT_ALLOWED) {
                switch (hand[0].record_id) {
                case ReimuCardMusouMyouju:
                    dispatch_spell_card_action(ReimuSpellMusouMyouju + SpellAirborne, window);
                    return;
                case ReimuCardMusouFuuin:
                    dispatch_spell_card_action(ReimuSpellMusouFuuin + SpellAirborne, window);
                    return;
                case ReimuCardMeijuAntou:
                    dispatch_spell_card_action(ReimuSpellMeijuAntou + SpellAirborne, window);
                    return;
                }
            }
            if (spirit >= 200 && CANCEL_BY_HIT_ALLOWED) {
                if (secondary_command_flags & COMMAND_421_C) {
                    if (skill_levels[ReimuLevelFuumaAkuuketsu] >= 1 &&
                        SKILL_ALLOWED(ReimuSkillFuumaAkuuketsu + SkillStrong,
                                      skill_cancel_blocked_2))
                        START_SKILL(ReimuSkillFuumaAkuuketsu + SkillStrong, skill_cancel_blocked_2);
                    if (skill_levels[ReimuLevelFuumaAkuuketsu] == 0 &&
                        skill_levels[ReimuLevelSetsunaAkuuketsu] == 0 &&
                        SKILL_ALLOWED(ReimuSkillAkuuketsu + SkillStrong, skill_cancel_blocked_2))
                        START_SKILL(ReimuSkillAkuuketsu + SkillStrong, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_421_B) {
                    if (skill_levels[ReimuLevelFuumaAkuuketsu] >= 1 &&
                        SKILL_ALLOWED(ReimuSkillFuumaAkuuketsu, skill_cancel_blocked_2))
                        START_SKILL(ReimuSkillFuumaAkuuketsu, skill_cancel_blocked_2);
                    if (skill_levels[ReimuLevelFuumaAkuuketsu] == 0 &&
                        skill_levels[ReimuLevelSetsunaAkuuketsu] == 0 &&
                        SKILL_ALLOWED(ReimuSkillAkuuketsu, skill_cancel_blocked_2))
                        START_SKILL(ReimuSkillAkuuketsu, skill_cancel_blocked_2);
                }
                if ((secondary_command_flags & COMMAND_214_C) &&
                    skill_levels[ReimuLevelKeibakujin] == 0 &&
                    skill_levels[ReimuLevelJoochijin] == 0 &&
                    SKILL_ALLOWED(ReimuSkillKeiseijin + SkillAirborneStrong,
                                  skill_cancel_blocked_1))
                    START_SKILL(ReimuSkillKeiseijin + SkillAirborneStrong, skill_cancel_blocked_1);
                if ((secondary_command_flags & COMMAND_214_B) &&
                    skill_levels[ReimuLevelKeibakujin] == 0 &&
                    skill_levels[ReimuLevelJoochijin] == 0 &&
                    SKILL_ALLOWED(ReimuSkillKeiseijin + SkillAirborne, skill_cancel_blocked_1))
                    START_SKILL(ReimuSkillKeiseijin + SkillAirborne, skill_cancel_blocked_1);
                if (secondary_command_flags & COMMAND_236_C) {
                    if (skill_levels[ReimuLevelSpreadAmulet] >= 1 &&
                        SKILL_ALLOWED(ReimuSkillSpreadAmulet + SkillAirborneStrong,
                                      skill_cancel_blocked_0))
                        START_SKILL(ReimuSkillSpreadAmulet + SkillAirborneStrong,
                                    skill_cancel_blocked_0);
                    if (skill_levels[ReimuLevelYoukaiBuster] >= 1 &&
                        SKILL_ALLOWED(ReimuSkillYoukaiBuster + SkillAirborneStrong,
                                      skill_cancel_blocked_0))
                        START_SKILL(ReimuSkillYoukaiBuster + SkillAirborneStrong,
                                    skill_cancel_blocked_0);
                    if (skill_levels[ReimuLevelYoukaiBuster] == 0 &&
                        skill_levels[ReimuLevelSpreadAmulet] == 0 &&
                        SKILL_ALLOWED(ReimuSkillHakureiAmulet + SkillAirborne,
                                      skill_cancel_blocked_0))
                        START_SKILL(ReimuSkillHakureiAmulet + SkillAirborneStrong,
                                    skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_236_B) {
                    if (skill_levels[ReimuLevelSpreadAmulet] >= 1 &&
                        SKILL_ALLOWED(ReimuSkillSpreadAmulet + SkillAirborne,
                                      skill_cancel_blocked_0))
                        START_SKILL(ReimuSkillSpreadAmulet + SkillAirborne, skill_cancel_blocked_0);
                    if (skill_levels[ReimuLevelYoukaiBuster] >= 1 &&
                        SKILL_ALLOWED(ReimuSkillYoukaiBuster + SkillAirborne,
                                      skill_cancel_blocked_0))
                        START_SKILL(ReimuSkillYoukaiBuster + SkillAirborne, skill_cancel_blocked_0);
                    if (skill_levels[ReimuLevelYoukaiBuster] == 0 &&
                        skill_levels[ReimuLevelSpreadAmulet] == 0 &&
                        SKILL_ALLOWED(ReimuSkillHakureiAmulet + SkillAirborne,
                                      skill_cancel_blocked_0))
                        START_SKILL(ReimuSkillHakureiAmulet + SkillAirborne,
                                    skill_cancel_blocked_0);
                }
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
            if (current_action > FighterHitCancelOnlyFirst - 1 &&
                attack_state.collision_result != 0 &&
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
                input_vertical == 0 && FORWARD_HELD &&
                window <= lookup_command_gate_value(FighterDashShotB))
                START_ACTION(FighterDashShotB);
            if (CANCEL_BY_HIT_ALLOWED) {
                if (DOWN_HELD && FORWARD_HELD &&
                    window <= lookup_command_gate_value(FighterShot2B) && spirit >= 200)
                    START_ACTION(FighterShot2B);
                if (DOWN_HELD && window <= lookup_command_gate_value(FighterShot2B) &&
                    spirit >= 200)
                    START_ACTION(FighterShot2B);
                if (input_vertical == 0 && FORWARD_HELD &&
                    window <= lookup_command_gate_value(FighterShot6B) && spirit >= 200)
                    START_ACTION(FighterShot6B);
                if (window <= lookup_command_gate_value(FighterShotB) && spirit >= 200 &&
                    CANCEL_BY_HIT_ALLOWED)
                    START_ACTION(FighterShotB);
            }
        } else {
            if (CANCEL_BY_HIT_ALLOWED) {
                if (DOWN_HELD && window <= lookup_command_gate_value(FighterAirShot2B) &&
                    spirit >= 200)
                    START_ACTION(FighterAirShot2B);
                if (window <= lookup_command_gate_value(FighterAirShotB) && spirit >= 200 &&
                    CANCEL_BY_HIT_ALLOWED)
                    START_ACTION(FighterAirShotB);
            }
        }
    }
    if ((released_c > 0 && released_c < 3) || input_c == 2 ||
        previous_input.buttons[th105::InputButtonC] > 0) {
        if (ON_SURFACE) {
            if (current_action == FighterGroundDashForward && weather != WEATHER_SPRING_HAZE &&
                input_vertical == 0 && FORWARD_HELD &&
                window <= lookup_command_gate_value(FighterDashShotC))
                START_ACTION(FighterDashShotC);
            if (spirit >= 200 && CANCEL_BY_HIT_ALLOWED) {
                if (DOWN_HELD && FORWARD_HELD && window <= lookup_command_gate_value(FighterShot2C))
                    START_ACTION(FighterShot2C);
                if (DOWN_HELD && window <= lookup_command_gate_value(FighterShot2C))
                    START_ACTION(FighterShot2C);
                if (input_vertical == 0 && FORWARD_HELD &&
                    window <= lookup_command_gate_value(FighterShotC))
                    START_ACTION(FighterShotC);
                if (window <= lookup_command_gate_value(FighterShotC) && CANCEL_BY_HIT_ALLOWED)
                    START_ACTION(FighterShotC);
            }
        } else {
            if (spirit >= 200 && CANCEL_BY_HIT_ALLOWED) {
                if (DOWN_HELD && window <= lookup_command_gate_value(FighterAirShot2C))
                    START_ACTION(FighterAirShot2C);
                if (window <= lookup_command_gate_value(FighterAirShotC) && CANCEL_BY_HIT_ALLOWED)
                    START_ACTION(FighterAirShotC);
            }
        }
    }
}
