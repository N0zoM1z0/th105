#include "input/InputButtonIndex.hpp"
#include "battle/spell/Spell.hpp"
#include "characters/youmu/YoumuInputPolicy.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/Collision.hpp"
#include <cmath>
#include "characters/RosterFighters.hpp"
#include "characters/youmu/YoumuActions.hpp"
#include "characters/InputPolicyMacros.hpp"

using namespace th105;
void Youmu::choose_input_action()
{
    short const window = attack_state.sequence_block->input_window_or_clash_rank;
    unsigned const flags = attack_state.collision_frame->state_flags;
    unsigned const allow_attack_input = flags & PatAllowFighterAttackInput;
    unsigned const movement_override = flags & PatFighterMovementInputOverride;
    if (input_ab == 1 && current_action <= FighterSkillActionLast) {
        input_ab = 4;
        rotate_hand();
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
                can_afford_hand_card(0)) {
                if (try_use_skill_or_system_card(window))
                    return;
                if (window <= 100 && hand[0].record_id >= FighterSpellCardFirst &&
                    hand[0].record_id <= FighterSpellCardLast && CANCEL_BY_HIT_ALLOWED) {
                    switch (hand[0].record_id) {
                    case YoumuCardGenseiZan:
                        start_spell_card(YoumuSpellGenseiZan, window);
                        return;
                    case YoumuCardMeisouZan:
                        start_spell_card(YoumuSpellMeisouZan, window);
                        return;
                    case YoumuCardYuumeiNoKurin:
                        start_spell_card(YoumuSpellYuumeiNoKurin, window);
                        return;
                    case YoumuCardMiraiEigouZan:
                        start_spell_card(YoumuSpellMiraiEigouZan, window);
                        return;
                    case YoumuCardMeishinJikouZan:
                        start_spell_card(YoumuSpellMeishinJikouZan, window);
                        return;
                    case YoumuCardYuumeiGumonji:
                        start_spell_card(YoumuSpellYuumeiGumonji, window);
                        return;
                    case YoumuCardOukaSenSen:
                        start_spell_card(YoumuSpellOukaSenSen, window);
                        return;
                    case YoumuCardJoubutsuTokudatsuZan:
                        start_spell_card(YoumuSpellJoubutsuTokudatsuZan, window);
                        return;
                    }
                }
            }
            if (spirit >= 0 && (secondary_command_flags & (COMMAND_214_B | COMMAND_214_C)) &&
                current_action == YoumuSkillShoujiRutenZan) {
                if (sequence_index == 1 && frame_index >= 6) {
                    reset_input_history(this);
                    set_action(YoumuSkillShoujiRutenZan);
                    select_sequence(2);
                }
                if (sequence_index == 0 && frame_index >= 7) {
                    if ((secondary_command_flags & COMMAND_214_C) &&
                        skill_levels[YoumuLevelShoujiRutenZan] >= 2) {
                        reset_input_history(this);
                        set_action(YoumuSkillShoujiRutenZan);
                        select_sequence(6);
                    } else {
                        reset_input_history(this);
                        set_action(YoumuSkillShoujiRutenZan);
                        select_sequence(1);
                    }
                }
            }
            if (spirit >= 200 && CANCEL_BY_HIT_ALLOWED) {
                if (secondary_command_flags & COMMAND_623_C) {
                    if (skill_levels[YoumuLevelKeiganKen] >= 1 &&
                        SKILL_ALLOWED(YoumuSkillKeiganKen + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL(YoumuSkillKeiganKen + SkillStrong, skill_cancel_blocked_1);
                    if (skill_levels[YoumuLevelFushiOriMuken] >= 1 &&
                        SKILL_ALLOWED(YoumuSkillFushiOriMuken + SkillStrong,
                                      skill_cancel_blocked_1))
                        START_SKILL(YoumuSkillFushiOriMuken + SkillStrong, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(YoumuSkillGengetsuZan + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL(YoumuSkillGengetsuZan + SkillStrong, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_623_B) {
                    if (skill_levels[YoumuLevelKeiganKen] >= 1 &&
                        SKILL_ALLOWED(YoumuSkillKeiganKen, skill_cancel_blocked_1))
                        START_SKILL(YoumuSkillKeiganKen, skill_cancel_blocked_1);
                    if (skill_levels[YoumuLevelFushiOriMuken] >= 1 &&
                        SKILL_ALLOWED(YoumuSkillFushiOriMuken, skill_cancel_blocked_1))
                        START_SKILL(YoumuSkillFushiOriMuken, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(YoumuSkillGengetsuZan, skill_cancel_blocked_1))
                        START_SKILL(YoumuSkillGengetsuZan, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[YoumuLevelSlot2Form2] >= 1 &&
                        SKILL_ALLOWED(FighterSkillSlot3First + 10, skill_cancel_blocked_2))
                        START_SKILL(FighterSkillSlot3First + 10, skill_cancel_blocked_2);
                    if (skill_levels[YoumuLevelShinshouZan] >= 1 &&
                        SKILL_ALLOWED(YoumuSkillShinshouZan + SkillStrong, skill_cancel_blocked_2))
                        START_SKILL(YoumuSkillShinshouZan + SkillStrong, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(YoumuSkillShoujiRutenZan, skill_cancel_blocked_2))
                        START_SKILL(YoumuSkillShoujiRutenZan, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[YoumuLevelSlot2Form2] >= 1 &&
                        SKILL_ALLOWED(FighterSkillSlot3First + 10, skill_cancel_blocked_2))
                        START_SKILL(FighterSkillSlot3First + 10, skill_cancel_blocked_2);
                    if (skill_levels[YoumuLevelShinshouZan] >= 1 &&
                        SKILL_ALLOWED(YoumuSkillShinshouZan, skill_cancel_blocked_2))
                        START_SKILL(YoumuSkillShinshouZan, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(YoumuSkillShoujiRutenZan, skill_cancel_blocked_2))
                        START_SKILL(YoumuSkillShoujiRutenZan, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_236_C) {
                    if (skill_levels[YoumuLevelKekkaFuzaZan] >= 1 &&
                        SKILL_ALLOWED(YoumuSkillKekkaFuzaZan + SkillStrong, skill_cancel_blocked_0))
                        START_SKILL(YoumuSkillKekkaFuzaZan + SkillStrong, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(YoumuSkillHanshaGekaiZan, skill_cancel_blocked_0))
                        START_SKILL(YoumuSkillHanshaGekaiZan, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_236_B) {
                    if (skill_levels[YoumuLevelKekkaFuzaZan] >= 1 &&
                        SKILL_ALLOWED(YoumuSkillKekkaFuzaZan, skill_cancel_blocked_0))
                        START_SKILL(YoumuSkillKekkaFuzaZan, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(YoumuSkillHanshaGekaiZan, skill_cancel_blocked_0))
                        START_SKILL(YoumuSkillHanshaGekaiZan, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_2N2_C) {
                    if (skill_levels[YoumuLevelKushibiHanshin] >= 1 &&
                        SKILL_ALLOWED(YoumuSkillKushibiHanshin + SkillStrong,
                                      skill_cancel_blocked_3))
                        START_SKILL(YoumuSkillKushibiHanshin + SkillStrong, skill_cancel_blocked_3);
                    if (skill_levels[YoumuLevelAshikiTama] >= 1 &&
                        SKILL_ALLOWED(YoumuSkillAshikiTama + SkillStrong, skill_cancel_blocked_3))
                        START_SKILL(YoumuSkillAshikiTama + SkillStrong, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(YoumuSkillYorimashiNoBaku + SkillStrong,
                                      skill_cancel_blocked_3))
                        START_SKILL(YoumuSkillYorimashiNoBaku + SkillStrong,
                                    skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_2N2_B) {
                    if (skill_levels[YoumuLevelKushibiHanshin] >= 1 &&
                        SKILL_ALLOWED(YoumuSkillKushibiHanshin, skill_cancel_blocked_3))
                        START_SKILL(YoumuSkillKushibiHanshin, skill_cancel_blocked_3);
                    if (skill_levels[YoumuLevelAshikiTama] >= 1 &&
                        SKILL_ALLOWED(YoumuSkillAshikiTama, skill_cancel_blocked_3))
                        START_SKILL(YoumuSkillAshikiTama, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(YoumuSkillYorimashiNoBaku, skill_cancel_blocked_3))
                        START_SKILL(YoumuSkillYorimashiNoBaku, skill_cancel_blocked_3);
                }
            }
        } else {
            if (((input_bc > 0 && input_bc < 3) ||
                 previous_input.buttons[th105::InputButtonBC] > 0) &&
                can_afford_hand_card(0) && window <= 100 &&
                hand[0].record_id >= FighterSpellCardFirst &&
                hand[0].record_id <= FighterSpellCardLast && CANCEL_BY_HIT_ALLOWED) {
                reset_input_history(this);
                return;
            }
        }
    }

    if (weather != WEATHER_SPRING_HAZE && ((released_a > 0 && released_a < 3) || input_a == 2 ||
                                           previous_input.buttons[th105::InputButtonA] > 0)) {
        if (ON_SURFACE) {
            if (current_action == FighterGroundDashForward && input_vertical == 0 && FORWARD_HELD &&
                window <= cancel_window_of(FighterDashAttackA))
                START_ACTION(FighterDashAttackA);
            if (CANCEL_BY_HIT_ALLOWED) {
                if (DOWN_HELD && FORWARD_HELD && window <= cancel_window_of(FighterAttack3A))
                    START_ACTION(FighterAttack3A);
                if (DOWN_HELD) {
                    float const delta = position_x - attack_state.opponent->position_x;
                    float const distance = std::fabs(delta);
                    if (distance > 100.0 && window <= cancel_window_of(YoumuAttackFar2A) &&
                        CANCEL_BY_HIT_ALLOWED)
                        START_ACTION(YoumuAttackFar2A);
                    if (window <= cancel_window_of(FighterAttack2A) ||
                        current_action == FighterAttack2A)
                        START_ACTION(FighterAttack2A);
                }
                if (input_vertical == 0 && FORWARD_HELD) {
                    if (current_action == FighterDashAttackA && sequence_index == 0) {
                        set_action(FighterDashAttackA);
                        select_sequence(1);
                        reset_input_snapshot();
                        return;
                    }
                    if (window <= cancel_window_of(FighterAttack6A))
                        START_ACTION(FighterAttack6A);
                }
            }
            if (current_action > FighterHitCancelOnlyFirst - 1 &&
                attack_state.collision_result != 0 &&
                attack_state.collision_result != th105::CollisionReversalContact) {
                if (current_action == FighterAttackAAAA)
                    START_ACTION(YoumuAttackAAAAA);
                if (current_action == FighterAttackAAA)
                    START_ACTION(FighterAttackAAAA);
                if (current_action == FighterAttackAA)
                    START_ACTION(FighterAttackAAA);
                if (current_action == FighterAttackA)
                    START_ACTION(FighterAttackAA);
            }
            float const delta = position_x - attack_state.opponent->position_x;
            float const distance = std::fabs(delta);
            if (distance > 90.0f && window <= cancel_window_of(FighterAttackFarA) &&
                CANCEL_BY_HIT_ALLOWED)
                START_ACTION(FighterAttackFarA);
            if (window <= cancel_window_of(FighterAttackA) && CANCEL_BY_HIT_ALLOWED)
                START_ACTION(FighterAttackA);
        } else {
            if (CANCEL_BY_HIT_ALLOWED) {
                if ((input_vertical < 0 || previous_input.vertical < 0) && input_horizontal == 0 &&
                    window <= cancel_window_of(FighterAirAttack8A))
                    START_ACTION(FighterAirAttack8A);
                if (DOWN_HELD && FORWARD_HELD && window <= cancel_window_of(FighterAirAttack2A))
                    START_ACTION(FighterAirAttack2A);
                if (DOWN_HELD && window <= cancel_window_of(FighterAirAttack2A))
                    START_ACTION(FighterAirAttack2A);
                if (input_vertical == 0 && FORWARD_HELD &&
                    window <= cancel_window_of(FighterAirAttack6A))
                    START_ACTION(FighterAirAttack6A);
                if (window <= cancel_window_of(FighterAirAttackA) && CANCEL_BY_HIT_ALLOWED)
                    START_ACTION(FighterAirAttackA);
            }
        }
    }
    if ((released_b > 0 && released_b < 3) || input_b == 2 ||
        previous_input.buttons[th105::InputButtonB] > 0) {
        if (ON_SURFACE) {
            if (current_action == FighterGroundDashForward && weather != WEATHER_SPRING_HAZE &&
                input_vertical == 0 && FORWARD_HELD && window <= cancel_window_of(FighterDashShotB))
                START_ACTION(FighterDashShotB);
            if (CANCEL_BY_HIT_ALLOWED) {
                if (DOWN_HELD && FORWARD_HELD && window <= cancel_window_of(FighterShot2B) &&
                    spirit >= 200)
                    START_ACTION(FighterShot2B);
                if (DOWN_HELD && window <= cancel_window_of(FighterShot2B) && spirit >= 200)
                    START_ACTION(FighterShot2B);
                if (input_vertical == 0 && FORWARD_HELD &&
                    window <= cancel_window_of(FighterShot6B) && spirit >= 200)
                    START_ACTION(FighterShot6B);
                if (window <= cancel_window_of(FighterShotB) && spirit >= 200 &&
                    CANCEL_BY_HIT_ALLOWED)
                    START_ACTION(FighterShotB);
            }
        } else {
            if (CANCEL_BY_HIT_ALLOWED) {
                if (DOWN_HELD && window <= cancel_window_of(FighterAirShot2B) && spirit >= 200)
                    START_ACTION(FighterAirShot2B);
                if (window <= cancel_window_of(FighterAirShotB) && spirit >= 200 &&
                    CANCEL_BY_HIT_ALLOWED)
                    START_ACTION(FighterAirShotB);
            }
        }
    }
    if ((released_c > 0 && released_c < 3) || input_c == 2 ||
        previous_input.buttons[th105::InputButtonC] > 0) {
        if (ON_SURFACE) {
            if (current_action == FighterGroundDashForward && weather != WEATHER_SPRING_HAZE &&
                input_vertical == 0 && FORWARD_HELD && window <= cancel_window_of(FighterDashShotC))
                START_ACTION(FighterDashShotC);
            if (spirit < 200)
                return;
            if (!CANCEL_BY_HIT_ALLOWED)
                return;
            if (DOWN_HELD && FORWARD_HELD && window <= cancel_window_of(FighterShot2C))
                START_ACTION(FighterShot2C);
            if (DOWN_HELD && window <= cancel_window_of(FighterShot2C))
                START_ACTION(FighterShot2C);
            if (input_vertical == 0 && FORWARD_HELD && window <= cancel_window_of(FighterShot6C))
                START_ACTION(FighterShot6C);
            if (window <= cancel_window_of(FighterShotC) && CANCEL_BY_HIT_ALLOWED)
                START_ACTION(FighterShotC);
        } else {
            if (spirit < 200)
                return;
            if (!CANCEL_BY_HIT_ALLOWED)
                return;
            if (DOWN_HELD && window <= cancel_window_of(FighterAirShot2C))
                START_ACTION(FighterAirShot2C);
            if (input_vertical == 0 && FORWARD_HELD && window <= cancel_window_of(FighterAirShot6C))
                START_ACTION(FighterAirShot6C);
            if (window <= cancel_window_of(FighterAirShotC) && CANCEL_BY_HIT_ALLOWED)
                START_ACTION(FighterAirShotC);
        }
    }
}
