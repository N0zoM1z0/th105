#include "input/InputButtonIndex.hpp"
#include "characters/patchouli/PatchouliInputPolicy.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/Collision.hpp"
#include <cmath>
#include "characters/RosterFighters.hpp"
#include "characters/patchouli/PatchouliActions.hpp"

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
#define BACKWARD (input_horizontal * facing < 0 || INPUT_SNAPSHOT.horizontal * facing < 0)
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

void Patchouli::dispatch_input()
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
                    case PatchouliCardStElmoPillar: dispatch_spell_card_action(PatchouliSpellStElmoPillar, window); return;
                    case PatchouliCardNoachianDeluge: dispatch_spell_card_action(PatchouliSpellNoachianDeluge, window); return;
                    case PatchouliCardElementalHarvester: dispatch_spell_card_action(PatchouliSpellElementalHarvester, window); return;
                    case PatchouliCardRoyalFlare: dispatch_spell_card_action(PatchouliSpellRoyalFlare, window); return;
                    case PatchouliCardSilentSelene: dispatch_spell_card_action(PatchouliSpellSilentSelene, window); return;
                    case ELEMENT_ORB_CARD: dispatch_spell_card_action(CAST_ELEMENT_ORBS, window); return;
                    case PatchouliCardJellyfishPrincess: dispatch_spell_card_action(PatchouliSpellJellyfishPrincess, window); return;
                    case PatchouliCardSatelliteHimawari: dispatch_spell_card_action(PatchouliSpellSatelliteHimawari, window); return;
                    case PatchouliCardPhotosynthesis: dispatch_spell_card_action(PatchouliSpellPhotosynthesis, window); return;
                    }
                }
            }
            if (spirit >= 200 && PERMITTED) {
                if (secondary_command_flags & COMMAND_623_C) {
                    if (skill_levels[PatchouliLevelFlashOfSpring] >= 1 && SKILL_ALLOWED(PatchouliSkillFlashOfSpring + SkillStrong, skill_cancel_blocked_2))
                        START_SKILL(PatchouliSkillFlashOfSpring + SkillStrong, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(PatchouliSkillSpringWind + SkillStrong, skill_cancel_blocked_2))
                        START_SKILL(PatchouliSkillSpringWind + SkillStrong, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_623_B) {
                    if (skill_levels[PatchouliLevelFlashOfSpring] >= 1 && SKILL_ALLOWED(PatchouliSkillFlashOfSpring, skill_cancel_blocked_2))
                        START_SKILL(PatchouliSkillFlashOfSpring, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(PatchouliSkillSpringWind, skill_cancel_blocked_2))
                        START_SKILL(PatchouliSkillSpringWind, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_421_C) {
                    if (skill_levels[PatchouliLevelEmeraldCity] >= 1 && SKILL_ALLOWED(PatchouliSkillEmeraldCity, skill_cancel_blocked_4))
                        START_SKILL(PatchouliSkillEmeraldCity, skill_cancel_blocked_4);
                    if (SKILL_ALLOWED(PatchouliSkillDoyouSpear + SkillStrong, skill_cancel_blocked_4))
                        START_SKILL(PatchouliSkillDoyouSpear + SkillStrong, skill_cancel_blocked_4);
                }
                if (secondary_command_flags & COMMAND_421_B) {
                    if (skill_levels[PatchouliLevelEmeraldCity] >= 1 && SKILL_ALLOWED(PatchouliSkillEmeraldCity, skill_cancel_blocked_4))
                        START_SKILL(PatchouliSkillEmeraldCity, skill_cancel_blocked_4);
                    if (SKILL_ALLOWED(PatchouliSkillDoyouSpear, skill_cancel_blocked_4))
                        START_SKILL(PatchouliSkillDoyouSpear, skill_cancel_blocked_4);
                }
                if (secondary_command_flags & COMMAND_236_C) {
                    if (skill_levels[PatchouliLevelSummerFlame] >= 1 && SKILL_ALLOWED(PatchouliSkillSummerFlame + SkillStrong, skill_cancel_blocked_0))
                        START_SKILL(PatchouliSkillSummerFlame + SkillStrong, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(PatchouliSkillSummerRed + SkillStrong, skill_cancel_blocked_0))
                        START_SKILL(PatchouliSkillSummerRed + SkillStrong, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_236_B) {
                    if (skill_levels[PatchouliLevelSummerFlame] >= 1 && SKILL_ALLOWED(PatchouliSkillSummerFlame, skill_cancel_blocked_0))
                        START_SKILL(PatchouliSkillSummerFlame, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(PatchouliSkillSummerRed, skill_cancel_blocked_0))
                        START_SKILL(PatchouliSkillSummerRed, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[PatchouliLevelSlot3Form2] >= 1 &&
                        SKILL_ALLOWED(FighterSkillSlot4First + 11, skill_cancel_blocked_3))
                        START_SKILL(FighterSkillSlot4First + 11, skill_cancel_blocked_3);
                    if (skill_levels[PatchouliLevelAutumnBlade] >= 1 && SKILL_ALLOWED(PatchouliSkillAutumnBlade + SkillStrong, skill_cancel_blocked_3))
                        START_SKILL(PatchouliSkillAutumnBlade + SkillStrong, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(PatchouliSkillAutumnEdge + SkillStrong, skill_cancel_blocked_3))
                        START_SKILL(PatchouliSkillAutumnEdge + SkillStrong, skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[PatchouliLevelSlot3Form2] >= 1 &&
                        SKILL_ALLOWED(FighterSkillSlot4First + 10, skill_cancel_blocked_3))
                        START_SKILL(FighterSkillSlot4First + 10, skill_cancel_blocked_3);
                    if (skill_levels[PatchouliLevelAutumnBlade] >= 1 && SKILL_ALLOWED(PatchouliSkillAutumnBlade, skill_cancel_blocked_3))
                        START_SKILL(PatchouliSkillAutumnBlade, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(PatchouliSkillAutumnEdge, skill_cancel_blocked_3))
                        START_SKILL(PatchouliSkillAutumnEdge, skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_2N2_C) {
                    if (skill_levels[PatchouliLevelCondensedBubble] >= 1 && SKILL_ALLOWED(PatchouliSkillCondensedBubble + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL(PatchouliSkillCondensedBubble + SkillStrong, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(PatchouliSkillWinterElement + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL(PatchouliSkillWinterElement + SkillStrong, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_2N2_B) {
                    if (skill_levels[PatchouliLevelCondensedBubble] >= 1 && SKILL_ALLOWED(PatchouliSkillCondensedBubble, skill_cancel_blocked_1))
                        START_SKILL(PatchouliSkillCondensedBubble, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(PatchouliSkillWinterElement, skill_cancel_blocked_1))
                        START_SKILL(PatchouliSkillWinterElement, skill_cancel_blocked_1);
                }
            }
        } else {
            if (((input_bc > 0 && input_bc < 3) ||
                 static_cast<unsigned>(INPUT_SNAPSHOT.buttons[th105::InputButtonBC]) > 0) &&
                can_afford_hand_entry(0) && window <= 100 && hand[0].record_id >= FighterSpellCardFirst &&
                hand[0].record_id <= FighterSpellCardLast && PERMITTED &&
                hand[0].record_id == PatchouliCardNoachianDeluge) {
                dispatch_spell_card_action(PatchouliSpellNoachianDeluge + SpellAirborne, window);
                return;
            }
            if (spirit >= 200 && PERMITTED) {
                if ((secondary_command_flags & COMMAND_236_C) && skill_levels[PatchouliLevelSummerFlame] == 0 &&
                    skill_levels[PatchouliLevelSlot0Form2] == 0 && SKILL_ALLOWED(PatchouliSkillSummerRed + SkillAirborneStrong, skill_cancel_blocked_0))
                    START_SKILL(PatchouliSkillSummerRed + SkillAirborneStrong, skill_cancel_blocked_0);
                if ((secondary_command_flags & COMMAND_236_B) && skill_levels[PatchouliLevelSummerFlame] == 0 &&
                    skill_levels[PatchouliLevelSlot0Form2] == 0 && SKILL_ALLOWED(PatchouliSkillSummerRed + SkillAirborne, skill_cancel_blocked_0))
                    START_SKILL(PatchouliSkillSummerRed + SkillAirborne, skill_cancel_blocked_0);
                if ((secondary_command_flags & COMMAND_214_C) && skill_levels[PatchouliLevelAutumnBlade] >= 1 &&
                    SKILL_ALLOWED(PatchouliSkillAutumnBlade + SkillAirborneStrong, skill_cancel_blocked_3))
                    START_SKILL(PatchouliSkillAutumnBlade + SkillAirborneStrong, skill_cancel_blocked_3);
                if ((secondary_command_flags & COMMAND_214_B) && skill_levels[PatchouliLevelAutumnBlade] >= 1 &&
                    SKILL_ALLOWED(PatchouliSkillAutumnBlade + SkillAirborne, skill_cancel_blocked_3))
                    START_SKILL(PatchouliSkillAutumnBlade + SkillAirborne, skill_cancel_blocked_3);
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
                if (DOWN && window <= lookup_command_gate_value(FighterAttack2A)) ACTION(FighterAttack2A);
                if (input_vertical == 0 && FORWARD && window <= lookup_command_gate_value(FighterAttack6A)) ACTION(FighterAttack6A);
            }
            if (static_cast<int>(attack_state.collision_result) != 0 &&
                static_cast<int>(attack_state.collision_result) !=
                    th105::CollisionReversalContact) {
                if (current_action == FighterAttackAA) ACTION(FighterAttackAAA);
                if (current_action == FighterAttackA) ACTION(FighterAttackAA);
            }
            float const delta = position_x - attack_state.opponent->position_x;
            float const distance = static_cast<float>(std::fabs(delta));
            if (distance > 120.0 && window <= lookup_command_gate_value(FighterAttackFarA) && PERMITTED) ACTION(FighterAttackFarA);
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
            if (current_action == FighterGroundDashForward && weather != WEATHER_SPRING_HAZE &&
                input_vertical == 0 && FORWARD)
                ACTION(FighterDashShotB);
            if (PERMITTED) {
                if (DOWN && FORWARD && spirit >= 200 && window <= lookup_command_gate_value(FighterShot2B)) ACTION(FighterShot2B);
                if (DOWN && spirit >= 200 && window <= lookup_command_gate_value(FighterShot2B)) ACTION(FighterShot2B);
                if (input_vertical == 0) {
                    if (BACKWARD && spirit >= 200 && window <= lookup_command_gate_value(FighterShot4B)) ACTION(FighterShot4B);
                    if (input_vertical == 0 && FORWARD) {
                        if (spirit < 200) goto shot_c_inputs;
                        if (window <= lookup_command_gate_value(FighterShot6B)) ACTION(FighterShot6B);
                    }
                }
                if (spirit >= 200 && window <= lookup_command_gate_value(FighterShotB) && PERMITTED) ACTION(FighterShotB);
            }
        } else {
            if (PERMITTED) {
                if (DOWN && spirit >= 200 && window <= lookup_command_gate_value(FighterAirShot2B)) ACTION(FighterAirShot2B);
                if (input_vertical == 0 && BACKWARD) {
                    if (spirit < 200) goto shot_c_inputs;
                    if (window <= lookup_command_gate_value(FighterAirShot4B)) ACTION(FighterAirShot4B);
                }
                if (spirit >= 200 && window <= lookup_command_gate_value(FighterAirShotB) && PERMITTED) ACTION(FighterAirShotB);
            }
        }
    }
    shot_c_inputs:
    if ((released_c > 0 && released_c < 3) || static_cast<int>(input_c) == 2 || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[th105::InputButtonC]) > 0) {
        if (SURFACE) {
            if (current_action == FighterGroundDashForward && weather != WEATHER_SPRING_HAZE &&
                input_vertical == 0 && FORWARD)
                ACTION(FighterDashShotC);
            if (!PERMITTED) return;
            if (DOWN && FORWARD && spirit >= 200 && window <= lookup_command_gate_value(FighterShot2C)) ACTION(FighterShot2C);
            if (DOWN && spirit >= 200 && window <= lookup_command_gate_value(FighterShot2C)) ACTION(FighterShot2C);
            if (input_vertical == 0 && FORWARD) {
                if (spirit < 200) return;
                if (window <= lookup_command_gate_value(FighterShot6C)) ACTION(FighterShot6C);
            }
            if (spirit >= 200 && window <= lookup_command_gate_value(FighterShotC) && PERMITTED) ACTION(FighterShotC);
        } else {
            if (PERMITTED) {
                if (input_vertical <= 0) {
                    if (FORWARD && spirit >= 200 && window <= lookup_command_gate_value(FighterAirShot6C)) ACTION(FighterAirShot6C);
                    if (input_vertical <= 0) goto fallback_air_shot_c;
                }
                if (spirit < 200) return;
                if (window <= lookup_command_gate_value(FighterAirShot2C)) ACTION(FighterAirShot2C);
            }
            fallback_air_shot_c:
            if (spirit >= 200 && window <= lookup_command_gate_value(FighterAirShotC) && PERMITTED) ACTION(FighterAirShotC);
        }
    }
}

namespace th105 {
#undef ACTION
#undef START_SKILL
#undef BACKWARD
#undef FORWARD
#undef DOWN
#undef SKILL_ALLOWED
#undef SKILL_CANCEL_AVAILABLE
#undef PERMITTED
#undef SURFACE
}
