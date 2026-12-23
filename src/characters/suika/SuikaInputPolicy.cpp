#include "input/InputButtonIndex.hpp"
#include "battle/spell/Spell.hpp"
#include "characters/suika/SuikaInputPolicy.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/Collision.hpp"
#include <cmath>
#include "characters/RosterFighters.hpp"
#include "characters/suika/SuikaActions.hpp"
#include "characters/InputPolicyMacros.hpp"

using namespace th105;
void Suika::choose_input_action()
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
                    case SuikaCardTogakushiyamaNage:
                        start_spell_card(SuikaSpellTogakushiyamaNage, window);
                        return;
                    case SuikaCardKibakuNoJutsu:
                        start_spell_card(SuikaSpellKibakuNoJutsu, window);
                        return;
                    case SuikaCardMissingPower:
                        start_spell_card(SuikaSpellMissingPower, window);
                        return;
                    case SuikaCardTajikaraNage:
                        start_spell_card(SuikaSpellTajikaraNage, window);
                        return;
                    case SuikaCardSegakiShibari:
                        start_spell_card(SPIRIT_DRAIN_GRAB, window);
                        return;
                    case SuikaCardMissingPurplePower:
                        start_spell_card(GIANT_FORM, window);
                        return;
                    case SuikaCardUnshuuMusan:
                        start_spell_card(SuikaSpellUnshuuMusan, window);
                        return;
                    case SuikaCardRinkaJutsu:
                        start_spell_card(SuikaSpellRinkaJutsu, window);
                        return;
                    case SuikaCardOoeyamaMinagoroshi:
                        start_spell_card(SuikaSpellOoeyamaMinagoroshi, window);
                        return;
                    }
                }
            }
            if (spirit >= 200 && CANCEL_BY_HIT_ALLOWED) {
                if (secondary_command_flags & COMMAND_623_C) {
                    if (skill_levels[SuikaLevelHiOni] >= 1 &&
                        SKILL_ALLOWED(SuikaSkillHiOni + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL(SuikaSkillHiOni + SkillStrong, skill_cancel_blocked_1);
                    if (skill_levels[SuikaLevelJireiSo] >= 1 &&
                        SKILL_ALLOWED(SuikaSkillJireiSo + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL(SuikaSkillJireiSo + SkillStrong, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(SuikaSkillJireiMitsu + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL(SuikaSkillJireiMitsu + SkillStrong, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_623_B) {
                    if (skill_levels[SuikaLevelHiOni] >= 1 &&
                        SKILL_ALLOWED(SuikaSkillHiOni, skill_cancel_blocked_1))
                        START_SKILL(SuikaSkillHiOni, skill_cancel_blocked_1);
                    if (skill_levels[SuikaLevelJireiSo] >= 1 &&
                        SKILL_ALLOWED(SuikaSkillJireiSo, skill_cancel_blocked_1))
                        START_SKILL(SuikaSkillJireiSo, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(SuikaSkillJireiMitsu, skill_cancel_blocked_1))
                        START_SKILL(SuikaSkillJireiMitsu, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_236_C) {
                    if (skill_levels[SuikaLevelGanKiDama] >= 1 &&
                        SKILL_ALLOWED(SuikaSkillGanKiDama + SkillStrong, skill_cancel_blocked_0))
                        START_SKILL(SuikaSkillGanKiDama + SkillStrong, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(SuikaSkillYoukiMitsu + SkillStrong, skill_cancel_blocked_0))
                        START_SKILL(SuikaSkillYoukiMitsu + SkillStrong, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_236_B) {
                    if (skill_levels[SuikaLevelGanKiDama] >= 1 &&
                        SKILL_ALLOWED(SuikaSkillGanKiDama, skill_cancel_blocked_0))
                        START_SKILL(SuikaSkillGanKiDama, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(SuikaSkillYoukiMitsu, skill_cancel_blocked_0))
                        START_SKILL(SuikaSkillYoukiMitsu, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[SuikaLevelEnmu] >= 1 &&
                        SKILL_ALLOWED(SuikaSkillEnmu, skill_cancel_blocked_2))
                        START_SKILL(SuikaSkillEnmu, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(SuikaSkillYoukiSo + SkillStrong, skill_cancel_blocked_2))
                        START_SKILL(SuikaSkillYoukiSo + SkillStrong, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[SuikaLevelEnmu] >= 1 &&
                        SKILL_ALLOWED(SuikaSkillEnmu, skill_cancel_blocked_2))
                        START_SKILL(SuikaSkillEnmu, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(SuikaSkillYoukiSo, skill_cancel_blocked_2))
                        START_SKILL(SuikaSkillYoukiSo, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_2N2_C) {
                    if (skill_levels[SuikaLevelSoki] >= 1 &&
                        SKILL_ALLOWED(SuikaSkillSoki + SkillStrong, skill_cancel_blocked_3))
                        START_SKILL(SuikaSkillSoki + SkillStrong, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(SuikaSkillSuiki + SkillStrong, skill_cancel_blocked_3))
                        START_SKILL(SuikaSkillSuiki + SkillStrong, skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_2N2_B) {
                    if (skill_levels[SuikaLevelSoki] >= 1 &&
                        SKILL_ALLOWED(SuikaSkillSoki, skill_cancel_blocked_3))
                        START_SKILL(SuikaSkillSoki, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(SuikaSkillSuiki, skill_cancel_blocked_3))
                        START_SKILL(SuikaSkillSuiki, skill_cancel_blocked_3);
                }
            }
        } else {
            if (((input_bc > 0 && input_bc < 3) ||
                 previous_input.buttons[th105::InputButtonBC] > 0) &&
                can_afford_hand_card(0) && window <= 100 &&
                hand[0].record_id >= FighterSpellCardFirst &&
                hand[0].record_id <= FighterSpellCardLast && CANCEL_BY_HIT_ALLOWED &&
                hand[0].record_id == SuikaCardTogakushiyamaNage) {
                start_spell_card(SuikaSpellTogakushiyamaNage + SpellAirborne, window);
                return;
            }
            if (spirit >= 200 && CANCEL_BY_HIT_ALLOWED) {
                if ((secondary_command_flags & COMMAND_623_C) &&
                    skill_levels[SuikaLevelJireiSo] == 0 && skill_levels[SuikaLevelHiOni] == 0 &&
                    SKILL_ALLOWED(SuikaSkillJireiMitsu + SkillAirborneStrong,
                                  skill_cancel_blocked_1))
                    START_SKILL(SuikaSkillJireiMitsu + SkillAirborneStrong, skill_cancel_blocked_1);
                if ((secondary_command_flags & COMMAND_623_B) &&
                    skill_levels[SuikaLevelJireiSo] == 0 && skill_levels[SuikaLevelHiOni] == 0 &&
                    SKILL_ALLOWED(SuikaSkillJireiMitsu + SkillAirborne, skill_cancel_blocked_1))
                    START_SKILL(SuikaSkillJireiMitsu + SkillAirborne, skill_cancel_blocked_1);
                if ((secondary_command_flags & COMMAND_236_C) &&
                    skill_levels[SuikaLevelGanKiDama] >= 1 &&
                    SKILL_ALLOWED(SuikaSkillGanKiDama + SkillAirborneStrong,
                                  skill_cancel_blocked_0))
                    START_SKILL(SuikaSkillGanKiDama + SkillAirborneStrong, skill_cancel_blocked_0);
                if ((secondary_command_flags & COMMAND_236_B) &&
                    skill_levels[SuikaLevelGanKiDama] >= 1 &&
                    SKILL_ALLOWED(SuikaSkillGanKiDama + SkillAirborne, skill_cancel_blocked_0))
                    START_SKILL(SuikaSkillGanKiDama + SkillAirborne, skill_cancel_blocked_0);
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
                if (DOWN_HELD && window <= cancel_window_of(FighterAttack2A))
                    START_ACTION(FighterAttack2A);
                if (input_vertical == 0 && FORWARD_HELD &&
                    window <= cancel_window_of(FighterAttack6A))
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
            if (distance > 160.0f && window <= cancel_window_of(FighterAttackFarA) &&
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
                input_vertical == 0 && FORWARD_HELD)
                START_ACTION(FighterDashShotB);
            if (CANCEL_BY_HIT_ALLOWED) {
                if (DOWN_HELD && FORWARD_HELD && spirit >= 200 &&
                    window <= cancel_window_of(FighterShot2B))
                    START_ACTION(FighterShot2B);
                if (DOWN_HELD && spirit >= 200 && window <= cancel_window_of(FighterShot2B))
                    START_ACTION(FighterShot2B);
                if (input_vertical == 0 && FORWARD_HELD) {
                    if (spirit < 200)
                        goto c_button_inputs;
                    if (window <= cancel_window_of(FighterShot6B))
                        START_ACTION(FighterShot6B);
                }
                if (spirit >= 200 && window <= cancel_window_of(FighterShotB) &&
                    CANCEL_BY_HIT_ALLOWED)
                    START_ACTION(FighterShotB);
            }
        } else {
            if (CANCEL_BY_HIT_ALLOWED) {
                if (DOWN_HELD && spirit >= 200 && window <= cancel_window_of(FighterAirShot2B))
                    START_ACTION(FighterAirShot2B);
                if (input_vertical == 0 && FORWARD_HELD) {
                    if (spirit < 200)
                        goto c_button_inputs;
                    if (window <= cancel_window_of(FighterAirShot6B))
                        START_ACTION(FighterAirShot6B);
                }
                if (spirit >= 200 && window <= cancel_window_of(FighterAirShotB) &&
                    CANCEL_BY_HIT_ALLOWED)
                    START_ACTION(FighterAirShotB);
            }
        }
    }
c_button_inputs:
    if ((released_c > 0 && released_c < 3) || input_c == 2 ||
        previous_input.buttons[th105::InputButtonC] > 0) {
        if (ON_SURFACE) {
            if (current_action == FighterGroundDashForward && weather != WEATHER_SPRING_HAZE &&
                input_vertical == 0 && FORWARD_HELD)
                START_ACTION(FighterDashShotC);
            if (!CANCEL_BY_HIT_ALLOWED)
                return;
            if (DOWN_HELD && FORWARD_HELD && spirit >= 200 &&
                window <= cancel_window_of(FighterShot2C))
                START_ACTION(FighterShot2C);
            if (DOWN_HELD && spirit >= 200 && window <= cancel_window_of(FighterShot2C))
                START_ACTION(FighterShot2C);
            if (input_vertical == 0 && FORWARD_HELD) {
                if (spirit < 200)
                    return;
                if (window <= cancel_window_of(FighterShot6C))
                    START_ACTION(FighterShot6C);
            }
            if (spirit >= 200 && window <= cancel_window_of(FighterShotC) && CANCEL_BY_HIT_ALLOWED)
                START_ACTION(FighterShotC);
        } else {
            if (CANCEL_BY_HIT_ALLOWED) {
                if (input_vertical <= 0) {
                    if (FORWARD_HELD && spirit >= 200 &&
                        window <= cancel_window_of(FighterAirShot6C))
                        START_ACTION(FighterAirShot6C);
                    if (input_vertical <= 0)
                        goto fallback_air_shot_c;
                }
                if (spirit < 200)
                    return;
                if (window <= cancel_window_of(FighterAirShotC))
                    START_ACTION(FighterAirShotC);
            }
        fallback_air_shot_c:
            if (spirit >= 200 && window <= cancel_window_of(FighterAirShotC) &&
                CANCEL_BY_HIT_ALLOWED)
                START_ACTION(FighterAirShotC);
        }
    }
}
