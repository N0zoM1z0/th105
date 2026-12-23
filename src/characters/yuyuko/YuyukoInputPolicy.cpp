#include "input/InputButtonIndex.hpp"
#include "battle/spell/Spell.hpp"
#include "characters/yuyuko/YuyukoInputPolicy.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/Collision.hpp"
#include <cmath>
#include "characters/RosterFighters.hpp"
#include "characters/yuyuko/YuyukoActions.hpp"
#include "characters/InputPolicyMacros.hpp"

using namespace th105;
void Yuyuko::dispatch_input()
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
            if (try_air_dash_back(window, movement_override, air_movement_limit, 1))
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
                    case YuyukoCardGhastlyDream:
                        dispatch_spell_card_action(YuyukoSpellGhastlyDream, window);
                        return;
                    case YuyukoCardYomotsuHirasaka:
                        dispatch_spell_card_action(YuyukoSpellYomotsuHirasaka, window);
                        return;
                    case YuyukoCardMujuNoYume:
                        dispatch_spell_card_action(YuyukoSpellMujuNoYume, window);
                        return;
                    case YuyukoCardKashoNoEimin:
                        dispatch_spell_card_action(YuyukoSpellKashoNoEimin, window);
                        return;
                    case YuyukoCardGensoukyouYomigaeri:
                        dispatch_spell_card_action(YuyukoSpellGensoukyouYomigaeri, window);
                        return;
                    case YuyukoCardMujuPromissoryNote:
                        dispatch_spell_card_action(YuyukoSpellMujuPromissoryNote, window);
                        return;
                    case YuyukoCardChouNoHane:
                        dispatch_spell_card_action(YuyukoSpellChouNoHane, window);
                        return;
                    case YuyukoCardAgehaShisou:
                        dispatch_spell_card_action(YuyukoSpellAgehaShisou, window);
                        return;
                    case YuyukoCardYuugaYuugatou:
                        dispatch_spell_card_action(YuyukoSpellYuugaYuugatou, window);
                        return;
                    }
                }
            }
            if (spirit >= 200 && CANCEL_BY_HIT_ALLOWED) {
                if (secondary_command_flags & COMMAND_623_C) {
                    if (skill_levels[YuyukoLevelSakasaByoubu] >= 1 &&
                        SKILL_ALLOWED(YuyukoSkillSakasaByoubu + SkillStrong,
                                      skill_cancel_blocked_3))
                        START_SKILL(YuyukoSkillSakasaByoubu + SkillStrong, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(YuyukoSkillKochouYumeNoMai + SkillStrong,
                                      skill_cancel_blocked_3))
                        START_SKILL(YuyukoSkillKochouYumeNoMai + SkillStrong,
                                    skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_623_B) {
                    if (skill_levels[YuyukoLevelSakasaByoubu] >= 1 &&
                        SKILL_ALLOWED(YuyukoSkillSakasaByoubu, skill_cancel_blocked_3))
                        START_SKILL(YuyukoSkillSakasaByoubu, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(YuyukoSkillKochouYumeNoMai, skill_cancel_blocked_3))
                        START_SKILL(YuyukoSkillKochouYumeNoMai, skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_421_C) {
                    if (skill_levels[YuyukoLevelYuureiNoKanmitsu] >= 1 &&
                        SKILL_ALLOWED(YuyukoSkillYuureiNoKanmitsu + SkillStrong,
                                      skill_cancel_blocked_2))
                        START_SKILL(YuyukoSkillYuureiNoKanmitsu + SkillStrong,
                                    skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(YuyukoSkillShikkaiHoukou + SkillStrong,
                                      skill_cancel_blocked_2))
                        START_SKILL(YuyukoSkillShikkaiHoukou + SkillStrong, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_421_B) {
                    if (skill_levels[YuyukoLevelYuureiNoKanmitsu] >= 1 &&
                        SKILL_ALLOWED(YuyukoSkillYuureiNoKanmitsu, skill_cancel_blocked_2))
                        START_SKILL(YuyukoSkillYuureiNoKanmitsu, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(YuyukoSkillShikkaiHoukou, skill_cancel_blocked_2))
                        START_SKILL(YuyukoSkillShikkaiHoukou, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[YuyukoLevelSphereBloom] >= 1 &&
                        SKILL_ALLOWED(YuyukoSkillSphereBloom + SkillStrong, skill_cancel_blocked_0))
                        START_SKILL(YuyukoSkillSphereBloom + SkillStrong, skill_cancel_blocked_0);
                    if (skill_levels[YuyukoLevelKoushiNoRei] >= 1 &&
                        SKILL_ALLOWED(YuyukoSkillKoushiNoRei + SkillStrong, skill_cancel_blocked_0))
                        START_SKILL(YuyukoSkillKoushiNoRei + SkillStrong, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(YuyukoSkillYuukochou + SkillStrong, skill_cancel_blocked_0))
                        START_SKILL(YuyukoSkillYuukochou + SkillStrong, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[YuyukoLevelSphereBloom] >= 1 &&
                        SKILL_ALLOWED(YuyukoSkillSphereBloom, skill_cancel_blocked_0))
                        START_SKILL(YuyukoSkillSphereBloom, skill_cancel_blocked_0);
                    if (skill_levels[YuyukoLevelKoushiNoRei] >= 1 &&
                        SKILL_ALLOWED(YuyukoSkillKoushiNoRei, skill_cancel_blocked_0))
                        START_SKILL(YuyukoSkillKoushiNoRei, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(YuyukoSkillYuukochou, skill_cancel_blocked_0))
                        START_SKILL(YuyukoSkillYuukochou, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_236_C) {
                    if (skill_levels[YuyukoLevelAgehaYari] >= 1 &&
                        SKILL_ALLOWED(YuyukoSkillAgehaYari, skill_cancel_blocked_1))
                        START_SKILL(YuyukoSkillAgehaYari, skill_cancel_blocked_1);
                    if (skill_levels[YuyukoLevelAgehaYari] == 0 &&
                        skill_levels[YuyukoLevelSlot1Form2] == 0 &&
                        SKILL_ALLOWED(YuyukoSkillMishouNoHikari + SkillStrong,
                                      skill_cancel_blocked_1))
                        START_SKILL(YuyukoSkillMishouNoHikari + SkillStrong,
                                    skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_236_B) {
                    if (skill_levels[YuyukoLevelAgehaYari] >= 1 &&
                        SKILL_ALLOWED(YuyukoSkillAgehaYari, skill_cancel_blocked_1))
                        START_SKILL(YuyukoSkillAgehaYari, skill_cancel_blocked_1);
                    if (skill_levels[YuyukoLevelAgehaYari] == 0 &&
                        skill_levels[YuyukoLevelSlot1Form2] == 0 &&
                        SKILL_ALLOWED(YuyukoSkillMishouNoHikari, skill_cancel_blocked_1))
                        START_SKILL(YuyukoSkillMishouNoHikari, skill_cancel_blocked_1);
                }
            }
        } else {
            if (((input_bc > 0 && input_bc < 3) ||
                 previous_input.buttons[th105::InputButtonBC] > 0) &&
                can_afford_hand_entry(0) && window <= 100 &&
                hand[0].record_id >= FighterSpellCardFirst &&
                hand[0].record_id <= FighterSpellCardLast && CANCEL_BY_HIT_ALLOWED) {
                switch (hand[0].record_id) {
                case YuyukoCardYomotsuHirasaka:
                    dispatch_spell_card_action(YuyukoSpellYomotsuHirasaka + SpellAirborne, window);
                    return;
                case YuyukoCardAgehaShisou:
                    dispatch_spell_card_action(YuyukoSpellAgehaShisou + SpellAirborne, window);
                    return;
                }
            }
            if (spirit >= 200 && CANCEL_BY_HIT_ALLOWED) {
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[YuyukoLevelSphereBloom] >= 1 &&
                        SKILL_ALLOWED(YuyukoSkillSphereBloom + SkillAirborneStrong,
                                      skill_cancel_blocked_0))
                        START_SKILL(YuyukoSkillSphereBloom + SkillAirborneStrong,
                                    skill_cancel_blocked_0);
                    if (skill_levels[YuyukoLevelKoushiNoRei] >= 1 &&
                        SKILL_ALLOWED(YuyukoSkillKoushiNoRei + SkillAirborneStrong,
                                      skill_cancel_blocked_0))
                        START_SKILL(YuyukoSkillKoushiNoRei + SkillAirborneStrong,
                                    skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(YuyukoSkillYuukochou + SkillAirborneStrong,
                                      skill_cancel_blocked_0))
                        START_SKILL(YuyukoSkillYuukochou + SkillAirborneStrong,
                                    skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[YuyukoLevelSphereBloom] >= 1 &&
                        SKILL_ALLOWED(YuyukoSkillSphereBloom + SkillAirborne,
                                      skill_cancel_blocked_0))
                        START_SKILL(YuyukoSkillSphereBloom + SkillAirborne, skill_cancel_blocked_0);
                    if (skill_levels[YuyukoLevelKoushiNoRei] >= 1 &&
                        SKILL_ALLOWED(YuyukoSkillKoushiNoRei + SkillAirborne,
                                      skill_cancel_blocked_0))
                        START_SKILL(YuyukoSkillKoushiNoRei + SkillAirborne, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(YuyukoSkillYuukochou + SkillAirborne, skill_cancel_blocked_0))
                        START_SKILL(YuyukoSkillYuukochou + SkillAirborne, skill_cancel_blocked_0);
                }
                if ((secondary_command_flags & COMMAND_236_C) &&
                    skill_levels[YuyukoLevelAgehaYari] == 0 &&
                    skill_levels[YuyukoLevelSlot1Form2] == 0 &&
                    SKILL_ALLOWED(YuyukoSkillMishouNoHikari + SkillAirborneStrong,
                                  skill_cancel_blocked_1))
                    START_SKILL(YuyukoSkillMishouNoHikari + SkillAirborneStrong,
                                skill_cancel_blocked_1);
                if ((secondary_command_flags & COMMAND_236_B) &&
                    skill_levels[YuyukoLevelAgehaYari] == 0 &&
                    skill_levels[YuyukoLevelSlot1Form2] == 0 &&
                    SKILL_ALLOWED(YuyukoSkillMishouNoHikari + SkillAirborne,
                                  skill_cancel_blocked_1))
                    START_SKILL(YuyukoSkillMishouNoHikari + SkillAirborne, skill_cancel_blocked_1);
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
            if (distance > 180.0f && window <= lookup_command_gate_value(FighterAttackFarA) &&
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
                    if (window <= lookup_command_gate_value(FighterShotB))
                        START_ACTION(FighterShotB);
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
