#include "input/InputButtonIndex.hpp"
#include "battle/spell/Spell.hpp"
#include "characters/komachi/KomachiInputPolicy.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/Collision.hpp"
#include <cmath>
#include "characters/RosterFighters.hpp"
#include "characters/komachi/KomachiActions.hpp"
#include "characters/InputPolicyMacros.hpp"

using namespace th105;
void Komachi::dispatch_input()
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
                    case KomachiCardRiverFlow:
                        dispatch_spell_card_action(KomachiSpellRiverFlow, window);
                        return;
                    case KomachiCardShortLife:
                        dispatch_spell_card_action(KomachiSpellShortLife, window);
                        return;
                    case KomachiCardWanderingFuyuurei:
                        dispatch_spell_card_action(KomachiSpellWanderingFuyuurei, window);
                        return;
                    case KomachiCardYaegiriFerry:
                        dispatch_spell_card_action(KomachiSpellYaegiriFerry, window);
                        return;
                    case KomachiCardFushakuShinmyou:
                        dispatch_spell_card_action(KomachiSpellFushakuShinmyou, window);
                        return;
                    case KomachiCardGrudgeJibakurei:
                        dispatch_spell_card_action(KomachiSpellGrudgeJibakurei, window);
                        return;
                    case KomachiCardSenbetsuScythe:
                        dispatch_spell_card_action(KomachiSpellSenbetsuScythe, window);
                        return;
                    case KomachiCardMugenNoHazama:
                        dispatch_spell_card_action(KomachiSpellMugenNoHazama, window);
                        return;
                    }
                }
            }
            if (spirit >= 200 && CANCEL_BY_HIT_ALLOWED) {
                if (secondary_command_flags & COMMAND_623_C) {
                    if (skill_levels[KomachiLevelSlot1Form2] >= 1 &&
                        SKILL_ALLOWED(FighterSkillSlot2First + 11, skill_cancel_blocked_1))
                        START_SKILL(FighterSkillSlot2First + 11, skill_cancel_blocked_1);
                    if (skill_levels[KomachiLevelShideNoKaze] >= 1 &&
                        SKILL_ALLOWED(KomachiSkillShideNoKaze + SkillStrong,
                                      skill_cancel_blocked_1))
                        START_SKILL(KomachiSkillShideNoKaze + SkillStrong, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(KomachiSkillJibakurei + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL(KomachiSkillJibakurei + SkillStrong, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_623_B) {
                    if (skill_levels[KomachiLevelSlot1Form2] >= 1 &&
                        SKILL_ALLOWED(FighterSkillSlot2First + 10, skill_cancel_blocked_1))
                        START_SKILL(FighterSkillSlot2First + 10, skill_cancel_blocked_1);
                    if (skill_levels[KomachiLevelShideNoKaze] >= 1 &&
                        SKILL_ALLOWED(KomachiSkillShideNoKaze, skill_cancel_blocked_1))
                        START_SKILL(KomachiSkillShideNoKaze, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(KomachiSkillJibakurei, skill_cancel_blocked_1))
                        START_SKILL(KomachiSkillJibakurei, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_236_C) {
                    if (skill_levels[KomachiLevelPassingHitodama] >= 1 &&
                        SKILL_ALLOWED(KomachiSkillPassingHitodama + SkillStrong,
                                      skill_cancel_blocked_0))
                        START_SKILL(KomachiSkillPassingHitodama + SkillStrong,
                                    skill_cancel_blocked_0);
                    if (skill_levels[KomachiLevelReaperScythe] >= 1 &&
                        SKILL_ALLOWED(KomachiSkillReaperScythe + SkillStrong,
                                      skill_cancel_blocked_0))
                        START_SKILL(KomachiSkillReaperScythe + SkillStrong, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(KomachiSkillMayowazuIkitaHitodama + SkillStrong,
                                      skill_cancel_blocked_0))
                        START_SKILL(KomachiSkillMayowazuIkitaHitodama + SkillStrong,
                                    skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_236_B) {
                    if (skill_levels[KomachiLevelPassingHitodama] >= 1 &&
                        SKILL_ALLOWED(KomachiSkillPassingHitodama, skill_cancel_blocked_0))
                        START_SKILL(KomachiSkillPassingHitodama, skill_cancel_blocked_0);
                    if (skill_levels[KomachiLevelReaperScythe] >= 1 &&
                        SKILL_ALLOWED(KomachiSkillReaperScythe, skill_cancel_blocked_0))
                        START_SKILL(KomachiSkillReaperScythe, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(KomachiSkillMayowazuIkitaHitodama, skill_cancel_blocked_0))
                        START_SKILL(KomachiSkillMayowazuIkitaHitodama, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[KomachiLevelLonelyJibakurei] >= 1 &&
                        SKILL_ALLOWED(KomachiSkillLonelyJibakurei + SkillStrong,
                                      skill_cancel_blocked_3))
                        START_SKILL(KomachiSkillLonelyJibakurei + SkillStrong,
                                    skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(KomachiSkillLazyFuyuurei + SkillStrong,
                                      skill_cancel_blocked_3))
                        START_SKILL(KomachiSkillLazyFuyuurei + SkillStrong, skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[KomachiLevelLonelyJibakurei] >= 1 &&
                        SKILL_ALLOWED(KomachiSkillLonelyJibakurei, skill_cancel_blocked_3))
                        START_SKILL(KomachiSkillLonelyJibakurei, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(KomachiSkillLazyFuyuurei, skill_cancel_blocked_3))
                        START_SKILL(KomachiSkillLazyFuyuurei, skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_2N2_C) {
                    if (skill_levels[KomachiLevelTrialWelcome] >= 1 &&
                        SKILL_ALLOWED(KomachiSkillTrialWelcome + SkillStrong,
                                      skill_cancel_blocked_2))
                        START_SKILL(KomachiSkillTrialWelcome + SkillStrong, skill_cancel_blocked_2);
                    if (skill_levels[KomachiLevelMugenNoMichi] >= 1 &&
                        SKILL_ALLOWED(KomachiSkillMugenNoMichi + SkillStrong,
                                      skill_cancel_blocked_2))
                        START_SKILL(KomachiSkillMugenNoMichi + SkillStrong, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(KomachiSkillDakkonNoGi + SkillStrong, skill_cancel_blocked_2))
                        START_SKILL(KomachiSkillDakkonNoGi + SkillStrong, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_2N2_B) {
                    if (skill_levels[KomachiLevelTrialWelcome] >= 1 &&
                        SKILL_ALLOWED(KomachiSkillTrialWelcome, skill_cancel_blocked_2))
                        START_SKILL(KomachiSkillTrialWelcome, skill_cancel_blocked_2);
                    if (skill_levels[KomachiLevelMugenNoMichi] >= 1 &&
                        SKILL_ALLOWED(KomachiSkillMugenNoMichi, skill_cancel_blocked_2))
                        START_SKILL(KomachiSkillMugenNoMichi, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(KomachiSkillDakkonNoGi, skill_cancel_blocked_2))
                        START_SKILL(KomachiSkillDakkonNoGi, skill_cancel_blocked_2);
                }
            }
        } else {
            if ((input_bc > 0 && input_bc < 3) || previous_input.buttons[th105::InputButtonBC] > 0)
                can_afford_hand_entry(0);
            if (spirit >= 200 && CANCEL_BY_HIT_ALLOWED) {
                if ((secondary_command_flags & COMMAND_236_C) &&
                    skill_levels[KomachiLevelReaperScythe] >= 1 &&
                    SKILL_ALLOWED(KomachiSkillReaperScythe + SkillAirborneStrong,
                                  skill_cancel_blocked_0))
                    START_SKILL(KomachiSkillReaperScythe + SkillAirborneStrong,
                                skill_cancel_blocked_0);
                if ((secondary_command_flags & COMMAND_236_B) &&
                    skill_levels[KomachiLevelReaperScythe] >= 1 &&
                    SKILL_ALLOWED(KomachiSkillReaperScythe + SkillAirborne, skill_cancel_blocked_0))
                    START_SKILL(KomachiSkillReaperScythe + SkillAirborne, skill_cancel_blocked_0);
                if ((secondary_command_flags & COMMAND_2N2_C) &&
                    skill_levels[KomachiLevelMugenNoMichi] == 0 &&
                    skill_levels[KomachiLevelTrialWelcome] == 0 &&
                    SKILL_ALLOWED(KomachiSkillDakkonNoGi + SkillAirborneStrong,
                                  skill_cancel_blocked_2))
                    START_SKILL(KomachiSkillDakkonNoGi + SkillAirborneStrong,
                                skill_cancel_blocked_2);
                if ((secondary_command_flags & COMMAND_2N2_B) &&
                    skill_levels[KomachiLevelMugenNoMichi] == 0 &&
                    skill_levels[KomachiLevelTrialWelcome] == 0 &&
                    SKILL_ALLOWED(KomachiSkillDakkonNoGi + SkillAirborne, skill_cancel_blocked_2))
                    START_SKILL(KomachiSkillDakkonNoGi + SkillAirborne, skill_cancel_blocked_2);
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
                if (DOWN_HELD && spirit >= 200 &&
                    window <= lookup_command_gate_value(FighterAirShot2B))
                    START_ACTION(FighterAirShot2B);
                if (input_vertical == 0 && FORWARD_HELD) {
                    if (spirit < 200)
                        goto group6fc;
                    if (window <= lookup_command_gate_value(FighterAirShot6B))
                        START_ACTION(FighterAirShot6B);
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
                window <= lookup_command_gate_value(REQUEST_ORB_BURSTS))
                START_ACTION(REQUEST_ORB_BURSTS);
            if (DOWN_HELD && spirit >= 200 &&
                window <= lookup_command_gate_value(REQUEST_ORB_BURSTS))
                START_ACTION(REQUEST_ORB_BURSTS);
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
