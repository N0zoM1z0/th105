#include "input/InputButtonIndex.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include "characters/youmu/YoumuInputPolicy.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/Collision.hpp"
#include <cmath>
#include "characters/RosterFighters.hpp"
#include "characters/youmu/YoumuActions.hpp"

using namespace th105;
namespace th105 {
#define SURFACE (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) != 0)
#define PERMITTED                                                                            \
    ((current_action > FighterHitCancelOnlyFirst - 1 && static_cast<int>(attack_state.collision_result) != 0 &&        \
      static_cast<int>(attack_state.collision_result) != th105::CollisionReversalContact) || \
     current_action < FighterHitCancelOnlyFirst)
#define SKILL_CANCEL_AVAILABLE(cancel_blocked)                                                \
    (current_action >= FighterSkillActionFirst && current_action <= FighterSkillActionLast && \
     (cancel_blocked) == 0)
#define SKILL_ALLOWED(key, cancel_blocked) (window <= lookup_command_gate_value(key) || SKILL_CANCEL_AVAILABLE(cancel_blocked))
#define INPUT_SNAPSHOT (previous_input)
#define DOWN (input_vertical > 0 || INPUT_SNAPSHOT.vertical > 0)
#define FORWARD (input_horizontal * facing > 0 || INPUT_SNAPSHOT.horizontal * facing > 0)
#define START_SKILL(key, cancel_blocked)          \
    {                                             \
        (cancel_blocked) = 1;                     \
        reset_input_history(this);                \
        if (window >= ComboCancelWindowThreshold) \
            combo_modifiers |= ComboSkillCancel;  \
        set_action(key);                          \
        return;                                   \
    }
#define ACTION(key) { set_action(key); reset_input_snapshot(); return; }
} // namespace th105

void Youmu::dispatch_input()
{
    short const window = attack_state.sequence_block->input_window_or_clash_rank;
    unsigned const flags = attack_state.collision_frame->state_flags;
    unsigned const allow_attack_input = flags & PatAllowFighterAttackInput;
    unsigned const movement_override = flags & PatFighterMovementInputOverride;
    if (static_cast<int>(input_ab) == 1 && current_action <= FighterSkillActionLast) {
        input_ab = 4;
        rotate_front_spell_sequence_entry_to_back();
        return;
    }
    if (allow_attack_input || movement_override) {
        if (secondary_command_flags >= FIGHTER_ACTION_REQUEST_FIRST && secondary_command_flags < FIGHTER_ACTION_REQUEST_END) {
            set_action(static_cast<unsigned short>(secondary_command_flags));
            reset_input_history(this);
            return;
        }
    }
    if (allow_attack_input || movement_override) {
        if (SURFACE) {
            if (movement_override && window >= 10 && try_high_jump_from_direction()) return;
            if (try_ground_border_escape()) return;
            if (try_high_jump_cancel(window, movement_override)) return;
            if (try_ground_dash(window, movement_override)) return;
        } else {
            if (try_air_border_escape()) return;
            int const air_movement_limit = (weather == WEATHER_WIND_AND_RAIN) + StandardAirMovementLimit;
            if (try_air_dash_forward(window, movement_override, air_movement_limit, 2)) return;
            if (try_air_dash_back(window, movement_override, air_movement_limit, 2)) return;
            if (try_start_flight(window, movement_override, air_movement_limit)) return;
        }
    }
    if (!allow_attack_input) return;
    if (skill_and_card_lock_frames == 0) {
        if (SURFACE) {
            if (((input_bc > 0 && input_bc < 3) || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[th105::InputButtonBC]) > 0) && can_afford_hand_entry(0)) {
                if (try_use_skill_or_system_card(window)) return;
                if (window <= 100 && hand[0].record_id >= FighterSpellCardFirst && hand[0].record_id <= FighterSpellCardLast && PERMITTED) {
                    switch (hand[0].record_id) {
                    case YoumuCardGenseiZan: dispatch_spell_card_action(YoumuSpellGenseiZan, window); return;
                    case YoumuCardMeisouZan: dispatch_spell_card_action(YoumuSpellMeisouZan, window); return;
                    case YoumuCardYuumeiNoKurin: dispatch_spell_card_action(YoumuSpellYuumeiNoKurin, window); return;
                    case YoumuCardMiraiEigouZan: dispatch_spell_card_action(YoumuSpellMiraiEigouZan, window); return;
                    case YoumuCardMeishinJikouZan: dispatch_spell_card_action(YoumuSpellMeishinJikouZan, window); return;
                    case YoumuCardYuumeiGumonji: dispatch_spell_card_action(YoumuSpellYuumeiGumonji, window); return;
                    case YoumuCardOukaSenSen: dispatch_spell_card_action(YoumuSpellOukaSenSen, window); return;
                    case YoumuCardJoubutsuTokudatsuZan: dispatch_spell_card_action(YoumuSpellJoubutsuTokudatsuZan, window); return;
                    }
                }
            }
            if (spirit >= 0 && (secondary_command_flags & (COMMAND_214_B | COMMAND_214_C)) && current_action == YoumuSkillShoujiRutenZan) {
                if (sequence_index == 1 && frame_index >= 6) {
                    reset_input_history(this); set_action(YoumuSkillShoujiRutenZan); select_sequence(2);
                }
                if (sequence_index == 0 && frame_index >= 7) {
                    if ((secondary_command_flags & COMMAND_214_C) && skill_levels[YoumuLevelShoujiRutenZan] >= 2) {
                        reset_input_history(this); set_action(YoumuSkillShoujiRutenZan); select_sequence(6);
                    } else {
                        reset_input_history(this); set_action(YoumuSkillShoujiRutenZan); select_sequence(1);
                    }
                }
            }
            if (spirit >= 200 && PERMITTED) {
                if (secondary_command_flags & COMMAND_623_C) {
                    if (skill_levels[YoumuLevelKeiganKen] >= 1 && SKILL_ALLOWED(YoumuSkillKeiganKen + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL(YoumuSkillKeiganKen + SkillStrong, skill_cancel_blocked_1);
                    if (skill_levels[YoumuLevelFushiOriMuken] >= 1 && SKILL_ALLOWED(YoumuSkillFushiOriMuken + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL(YoumuSkillFushiOriMuken + SkillStrong, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(YoumuSkillGengetsuZan + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL(YoumuSkillGengetsuZan + SkillStrong, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_623_B) {
                    if (skill_levels[YoumuLevelKeiganKen] >= 1 && SKILL_ALLOWED(YoumuSkillKeiganKen, skill_cancel_blocked_1))
                        START_SKILL(YoumuSkillKeiganKen, skill_cancel_blocked_1);
                    if (skill_levels[YoumuLevelFushiOriMuken] >= 1 && SKILL_ALLOWED(YoumuSkillFushiOriMuken, skill_cancel_blocked_1))
                        START_SKILL(YoumuSkillFushiOriMuken, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(YoumuSkillGengetsuZan, skill_cancel_blocked_1))
                        START_SKILL(YoumuSkillGengetsuZan, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[YoumuLevelSlot2Form2] >= 1 &&
                        SKILL_ALLOWED(FighterSkillSlot3First + 10, skill_cancel_blocked_2))
                        START_SKILL(FighterSkillSlot3First + 10, skill_cancel_blocked_2);
                    if (skill_levels[YoumuLevelShinshouZan] >= 1 && SKILL_ALLOWED(YoumuSkillShinshouZan + SkillStrong, skill_cancel_blocked_2))
                        START_SKILL(YoumuSkillShinshouZan + SkillStrong, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(YoumuSkillShoujiRutenZan, skill_cancel_blocked_2))
                        START_SKILL(YoumuSkillShoujiRutenZan, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[YoumuLevelSlot2Form2] >= 1 &&
                        SKILL_ALLOWED(FighterSkillSlot3First + 10, skill_cancel_blocked_2))
                        START_SKILL(FighterSkillSlot3First + 10, skill_cancel_blocked_2);
                    if (skill_levels[YoumuLevelShinshouZan] >= 1 && SKILL_ALLOWED(YoumuSkillShinshouZan, skill_cancel_blocked_2))
                        START_SKILL(YoumuSkillShinshouZan, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(YoumuSkillShoujiRutenZan, skill_cancel_blocked_2))
                        START_SKILL(YoumuSkillShoujiRutenZan, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_236_C) {
                    if (skill_levels[YoumuLevelKekkaFuzaZan] >= 1 && SKILL_ALLOWED(YoumuSkillKekkaFuzaZan + SkillStrong, skill_cancel_blocked_0))
                        START_SKILL(YoumuSkillKekkaFuzaZan + SkillStrong, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(YoumuSkillHanshaGekaiZan, skill_cancel_blocked_0))
                        START_SKILL(YoumuSkillHanshaGekaiZan, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_236_B) {
                    if (skill_levels[YoumuLevelKekkaFuzaZan] >= 1 && SKILL_ALLOWED(YoumuSkillKekkaFuzaZan, skill_cancel_blocked_0))
                        START_SKILL(YoumuSkillKekkaFuzaZan, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(YoumuSkillHanshaGekaiZan, skill_cancel_blocked_0))
                        START_SKILL(YoumuSkillHanshaGekaiZan, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_2N2_C) {
                    if (skill_levels[YoumuLevelKushibiHanshin] >= 1 && SKILL_ALLOWED(YoumuSkillKushibiHanshin + SkillStrong, skill_cancel_blocked_3))
                        START_SKILL(YoumuSkillKushibiHanshin + SkillStrong, skill_cancel_blocked_3);
                    if (skill_levels[YoumuLevelAshikiTama] >= 1 && SKILL_ALLOWED(YoumuSkillAshikiTama + SkillStrong, skill_cancel_blocked_3))
                        START_SKILL(YoumuSkillAshikiTama + SkillStrong, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(YoumuSkillYorimashiNoBaku + SkillStrong, skill_cancel_blocked_3))
                        START_SKILL(YoumuSkillYorimashiNoBaku + SkillStrong, skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_2N2_B) {
                    if (skill_levels[YoumuLevelKushibiHanshin] >= 1 && SKILL_ALLOWED(YoumuSkillKushibiHanshin, skill_cancel_blocked_3))
                        START_SKILL(YoumuSkillKushibiHanshin, skill_cancel_blocked_3);
                    if (skill_levels[YoumuLevelAshikiTama] >= 1 && SKILL_ALLOWED(YoumuSkillAshikiTama, skill_cancel_blocked_3))
                        START_SKILL(YoumuSkillAshikiTama, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(YoumuSkillYorimashiNoBaku, skill_cancel_blocked_3))
                        START_SKILL(YoumuSkillYorimashiNoBaku, skill_cancel_blocked_3);
                }
            }
        } else {
            if (((input_bc > 0 && input_bc < 3) || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[th105::InputButtonBC]) > 0) && can_afford_hand_entry(0)
                && window <= 100 && hand[0].record_id >= FighterSpellCardFirst && hand[0].record_id <= FighterSpellCardLast && PERMITTED) {
                reset_input_history(this);
                return;
            }
        }
    }

    if (weather != WEATHER_SPRING_HAZE &&
        ((released_a > 0 && released_a < 3) || static_cast<int>(input_a) == 2 ||
         static_cast<unsigned>(INPUT_SNAPSHOT.buttons[th105::InputButtonA]) > 0)) {
        if (SURFACE) {
            if (current_action == FighterGroundDashForward && input_vertical == 0 && FORWARD &&
                window <= lookup_command_gate_value(FighterDashAttackA))
                ACTION(FighterDashAttackA);
            if (PERMITTED) {
                if (DOWN && FORWARD && window <= lookup_command_gate_value(FighterAttack3A)) ACTION(FighterAttack3A);
                if (DOWN) {
                    float const delta = position_x - attack_state.opponent->position_x;
                    float const distance = static_cast<float>(std::fabs(delta));
                    if (distance > 100.0 && window <= lookup_command_gate_value(YoumuAttackFar2A) && PERMITTED) ACTION(YoumuAttackFar2A);
                    if (window <= lookup_command_gate_value(FighterAttack2A) || current_action == FighterAttack2A) ACTION(FighterAttack2A);
                }
                if (input_vertical == 0 && FORWARD) {
                    if (current_action == FighterDashAttackA && sequence_index == 0) {
                        set_action(FighterDashAttackA); select_sequence(1); reset_input_snapshot(); return;
                    }
                    if (window <= lookup_command_gate_value(FighterAttack6A)) ACTION(FighterAttack6A);
                }
            }
            if (current_action > FighterHitCancelOnlyFirst - 1 && static_cast<int>(attack_state.collision_result) != 0 &&
                static_cast<int>(attack_state.collision_result) !=
                    th105::CollisionReversalContact) {
                if (current_action == FighterAttackAAAA) ACTION(YoumuAttackAAAAA);
                if (current_action == FighterAttackAAA) ACTION(FighterAttackAAAA);
                if (current_action == FighterAttackAA) ACTION(FighterAttackAAA);
                if (current_action == FighterAttackA) ACTION(FighterAttackAA);
            }
            float const delta = position_x - attack_state.opponent->position_x;
            float const distance = static_cast<float>(std::fabs(delta));
            if (distance > 90.0f && window <= lookup_command_gate_value(FighterAttackFarA) && PERMITTED) ACTION(FighterAttackFarA);
            if (window <= lookup_command_gate_value(FighterAttackA) && PERMITTED) ACTION(FighterAttackA);
        } else {
            if (PERMITTED) {
                if ((input_vertical < 0 || INPUT_SNAPSHOT.vertical < 0) && input_horizontal == 0
                    && window <= lookup_command_gate_value(FighterAirAttack8A)) ACTION(FighterAirAttack8A);
                if (DOWN && FORWARD && window <= lookup_command_gate_value(FighterAirAttack2A)) ACTION(FighterAirAttack2A);
                if (DOWN && window <= lookup_command_gate_value(FighterAirAttack2A)) ACTION(FighterAirAttack2A);
                if (input_vertical == 0 && FORWARD && window <= lookup_command_gate_value(FighterAirAttack6A)) ACTION(FighterAirAttack6A);
                if (window <= lookup_command_gate_value(FighterAirAttackA) && PERMITTED) ACTION(FighterAirAttackA);
            }
        }
    }
    if ((released_b > 0 && released_b < 3) || static_cast<int>(input_b) == 2 || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[th105::InputButtonB]) > 0) {
        if (SURFACE) {
            if (current_action == FighterGroundDashForward && weather != WEATHER_SPRING_HAZE && input_vertical == 0 &&
                FORWARD && window <= lookup_command_gate_value(FighterDashShotB))
                ACTION(FighterDashShotB);
            if (PERMITTED) {
                if (DOWN && FORWARD && window <= lookup_command_gate_value(FighterShot2B) && spirit >= 200) ACTION(FighterShot2B);
                if (DOWN && window <= lookup_command_gate_value(FighterShot2B) && spirit >= 200) ACTION(FighterShot2B);
                if (input_vertical == 0 && FORWARD &&
                    window <= lookup_command_gate_value(FighterShot6B) && spirit >= 200)
                    ACTION(FighterShot6B);
                if (window <= lookup_command_gate_value(FighterShotB) && spirit >= 200 && PERMITTED) ACTION(FighterShotB);
            }
        } else {
            if (PERMITTED) {
                if (DOWN && window <= lookup_command_gate_value(FighterAirShot2B) && spirit >= 200) ACTION(FighterAirShot2B);
                if (window <= lookup_command_gate_value(FighterAirShotB) && spirit >= 200 && PERMITTED) ACTION(FighterAirShotB);
            }
        }
    }
    if ((released_c > 0 && released_c < 3) || static_cast<int>(input_c) == 2 || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[th105::InputButtonC]) > 0) {
        if (SURFACE) {
            if (current_action == FighterGroundDashForward && weather != WEATHER_SPRING_HAZE && input_vertical == 0 &&
                FORWARD && window <= lookup_command_gate_value(FighterDashShotC))
                ACTION(FighterDashShotC);
            if (spirit < 200) return;
            if (!PERMITTED) return;
            if (DOWN && FORWARD && window <= lookup_command_gate_value(FighterShot2C)) ACTION(FighterShot2C);
            if (DOWN && window <= lookup_command_gate_value(FighterShot2C)) ACTION(FighterShot2C);
            if (input_vertical == 0 && FORWARD && window <= lookup_command_gate_value(FighterShot6C)) ACTION(FighterShot6C);
            if (window <= lookup_command_gate_value(FighterShotC) && PERMITTED) ACTION(FighterShotC);
        } else {
            if (spirit < 200) return;
            if (!PERMITTED) return;
            if (DOWN && window <= lookup_command_gate_value(FighterAirShot2C)) ACTION(FighterAirShot2C);
            if (input_vertical == 0 && FORWARD && window <= lookup_command_gate_value(FighterAirShot6C)) ACTION(FighterAirShot6C);
            if (window <= lookup_command_gate_value(FighterAirShotC) && PERMITTED) ACTION(FighterAirShotC);
        }
    }
}

namespace th105 {
#undef ACTION
#undef START_SKILL
#undef FORWARD
#undef DOWN
#undef SKILL_ALLOWED
#undef SKILL_CANCEL_AVAILABLE
#undef PERMITTED
#undef SURFACE
}
