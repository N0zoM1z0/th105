#include "input/InputButtonIndex.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include "characters/marisa/MarisaInputPolicy.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/Collision.hpp"
#include <cmath>
#include "characters/RosterFighters.hpp"
#include "characters/marisa/MarisaActions.hpp"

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
        rotation_z = 0.0f;                        \
        return;                                   \
    }
#define ACTION_MODE(key, extra)                                      \
    {                                                                \
        set_action(key);                                             \
        if (orbit_lifetime_ticks > 0)                                \
            set_action(extra);                                       \
        reset_input_snapshot(); \
        return;                                                      \
    }
#define ACTION(key) { set_action(key); reset_input_snapshot(); return; }
} // namespace th105

void Marisa::dispatch_input()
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
                    case MarisaCardMasterSpark: dispatch_spell_card_action(MarisaSpellMasterSpark, window); return;
                    case FighterSpellCardFirst + 1: dispatch_spell_card_action(FighterSpellActionFirst + 1, window); return;
                    case MarisaCardFinalSpark: dispatch_spell_card_action(MarisaSpellFinalSpark, window); return;
                    case MarisaCardDragonMeteor: dispatch_spell_card_action(MarisaSpellDragonMeteor, window); return;
                    case FighterSpellCardFirst + 4: dispatch_spell_card_action(FighterSpellActionFirst + 4, window); return;
                    case MarisaCardStardustReverie: dispatch_spell_card_action(MarisaSpellStardustReverie, window); return;
                    case MarisaCardEscapeVelocity: dispatch_spell_card_action(MarisaSpellEscapeVelocity, window); return;
                    case MarisaCardBlazingStar: dispatch_spell_card_action(MarisaSpellBlazingStar, window); return;
                    case MarisaCardMeteonicShower: dispatch_spell_card_action(MarisaSpellMeteonicShower, window); return;
                    case FighterSpellCardFirst + 9: dispatch_spell_card_action(FighterSpellActionFirst + 9, window); return;
                    case FighterSpellCardFirst + 10: dispatch_spell_card_action(FighterSpellActionFirst + 10, window); return;
                    case MarisaCardLuminousStrike: dispatch_spell_card_action(MarisaSpellLuminousStrike, window); return;
                    case FighterSpellCardFirst + 12: dispatch_spell_card_action(FighterSpellActionFirst + 12, window); return;
                    case FighterSpellCardFirst + 13: dispatch_spell_card_action(FighterSpellActionFirst + 13, window); return;
                    case FighterSpellCardFirst + 14: dispatch_spell_card_action(FighterSpellActionFirst + 14, window); return;
                    case MarisaCardOrrerysSun: dispatch_spell_card_action(SUMMON_ORBITERS, window); return;
                    case FighterSpellCardFirst + 16: dispatch_spell_card_action(FighterSpellActionFirst + 16, window); return;
                    case FighterSpellCardFirst + 17: dispatch_spell_card_action(FighterSpellActionFirst + 17, window); return;
                    case FighterSpellCardFirst + 18: dispatch_spell_card_action(FighterSpellActionFirst + 18, window); return;
                    case MarisaCardFruitfulMasterSpark: dispatch_spell_card_action(MarisaSpellFruitfulMasterSpark, window); return;
                    }
                }
            }
            if (spirit >= 200 && PERMITTED) {
                if (secondary_command_flags & COMMAND_623_C) {
                    if (skill_levels[MarisaLevelStellarMissile] >= 1 && SKILL_ALLOWED(MarisaSkillStellarMissile + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL(MarisaSkillStellarMissile + SkillStrong, skill_cancel_blocked_1);
                    if (skill_levels[MarisaLevelBaskySweeper] >= 1 && SKILL_ALLOWED(MarisaSkillBaskySweeper + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL(MarisaSkillBaskySweeper + SkillStrong, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(MarisaSkillMiasmaSweep + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL(MarisaSkillMiasmaSweep + SkillStrong, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_623_B) {
                    if (skill_levels[MarisaLevelStellarMissile] >= 1 && SKILL_ALLOWED(MarisaSkillStellarMissile, skill_cancel_blocked_1))
                        START_SKILL(MarisaSkillStellarMissile, skill_cancel_blocked_1);
                    if (skill_levels[MarisaLevelBaskySweeper] >= 1 && SKILL_ALLOWED(MarisaSkillBaskySweeper, skill_cancel_blocked_1))
                        START_SKILL(MarisaSkillBaskySweeper, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(MarisaSkillMiasmaSweep, skill_cancel_blocked_1))
                        START_SKILL(MarisaSkillMiasmaSweep, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_236_C) {
                    if (skill_levels[MarisaLevelGreenSpread] >= 1 && SKILL_ALLOWED(MarisaSkillGreenSpread + SkillStrong, skill_cancel_blocked_3))
                        START_SKILL(MarisaSkillGreenSpread + SkillStrong, skill_cancel_blocked_3);
                    if (skill_levels[MarisaLevelNarrowSpark] >= 1 && SKILL_ALLOWED(MarisaSkillNarrowSpark + SkillStrong, skill_cancel_blocked_3))
                        START_SKILL(MarisaSkillNarrowSpark + SkillStrong, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(MarisaSkillMeteonicDebris + SkillStrong, skill_cancel_blocked_3))
                        START_SKILL(MarisaSkillMeteonicDebris + SkillStrong, skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_236_B) {
                    if (skill_levels[MarisaLevelGreenSpread] >= 1 && SKILL_ALLOWED(MarisaSkillGreenSpread, skill_cancel_blocked_3))
                        START_SKILL(MarisaSkillGreenSpread, skill_cancel_blocked_3);
                    if (skill_levels[MarisaLevelNarrowSpark] >= 1 && SKILL_ALLOWED(MarisaSkillNarrowSpark, skill_cancel_blocked_3))
                        START_SKILL(MarisaSkillNarrowSpark, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(MarisaSkillMeteonicDebris, skill_cancel_blocked_3))
                        START_SKILL(MarisaSkillMeteonicDebris, skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[MarisaLevelUpSweep] >= 1 && SKILL_ALLOWED(MarisaSkillUpSweep, skill_cancel_blocked_0))
                        START_SKILL(MarisaSkillUpSweep, skill_cancel_blocked_0);
                    if (skill_levels[MarisaLevelRadialStrike] >= 1 && SKILL_ALLOWED(MarisaSkillRadialStrike + SkillStrong, skill_cancel_blocked_0))
                        START_SKILL(MarisaSkillRadialStrike + SkillStrong, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(MarisaSkillWitchLeyLine, skill_cancel_blocked_0))
                        START_SKILL(MarisaSkillWitchLeyLine, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[MarisaLevelUpSweep] >= 1 && SKILL_ALLOWED(MarisaSkillUpSweep, skill_cancel_blocked_0))
                        START_SKILL(MarisaSkillUpSweep, skill_cancel_blocked_0);
                    if (skill_levels[MarisaLevelRadialStrike] >= 1 && SKILL_ALLOWED(MarisaSkillRadialStrike, skill_cancel_blocked_0))
                        START_SKILL(MarisaSkillRadialStrike, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(MarisaSkillWitchLeyLine, skill_cancel_blocked_0))
                        START_SKILL(MarisaSkillWitchLeyLine, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_2N2_C) {
                    if (skill_levels[MarisaLevelSlot2Form2] >= 1 &&
                        SKILL_ALLOWED(FighterSkillSlot3First + 11, skill_cancel_blocked_2))
                        START_SKILL(FighterSkillSlot3First + 11, skill_cancel_blocked_2);
                    if (skill_levels[MarisaLevelDevildomTorch] >= 1 && SKILL_ALLOWED(MarisaSkillDevildomTorch, skill_cancel_blocked_2))
                        START_SKILL(MarisaSkillDevildomTorch, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(MarisaSkillGroundStardust + SkillStrong, skill_cancel_blocked_2))
                        START_SKILL(MarisaSkillGroundStardust + SkillStrong, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_2N2_B) {
                    if (skill_levels[MarisaLevelSlot2Form2] >= 1 &&
                        SKILL_ALLOWED(FighterSkillSlot3First + 10, skill_cancel_blocked_2))
                        START_SKILL(FighterSkillSlot3First + 10, skill_cancel_blocked_2);
                    if (skill_levels[MarisaLevelDevildomTorch] >= 1 && SKILL_ALLOWED(MarisaSkillDevildomTorch, skill_cancel_blocked_2))
                        START_SKILL(MarisaSkillDevildomTorch, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(MarisaSkillGroundStardust, skill_cancel_blocked_2))
                        START_SKILL(MarisaSkillGroundStardust, skill_cancel_blocked_2);
                }
            }
        } else {
            if (((input_bc > 0 && input_bc < 3) || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[th105::InputButtonBC]) > 0) && can_afford_hand_entry(0)
                && window <= 100 && hand[0].record_id >= FighterSpellCardFirst && hand[0].record_id <= FighterSpellCardLast && PERMITTED) {
                switch (hand[0].record_id) {
                case MarisaCardDragonMeteor: dispatch_spell_card_action(MarisaSpellDragonMeteor, window); return;
                case MarisaCardStardustReverie: dispatch_spell_card_action(MarisaSpellStardustReverie, window); return;
                case MarisaCardBlazingStar: dispatch_spell_card_action(MarisaSpellBlazingStar, window); return;
                case MarisaCardMeteonicShower: dispatch_spell_card_action(MarisaSpellMeteonicShower + SpellAirborne, window); return;
                }
            }
            if (spirit >= 200 && PERMITTED) {
                if (secondary_command_flags & COMMAND_236_C) {
                    if (skill_levels[MarisaLevelGreenSpread] >= 1 && SKILL_ALLOWED(MarisaSkillGreenSpread + SkillAirborneStrong, skill_cancel_blocked_3))
                        START_SKILL(MarisaSkillGreenSpread + SkillAirborneStrong, skill_cancel_blocked_3);
                    if (skill_levels[MarisaLevelNarrowSpark] >= 1 && SKILL_ALLOWED(MarisaSkillNarrowSpark + SkillAirborneStrong, skill_cancel_blocked_3))
                        START_SKILL(MarisaSkillNarrowSpark + SkillAirborneStrong, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(MarisaSkillMeteonicDebris + SkillAirborneStrong, skill_cancel_blocked_3))
                        START_SKILL(MarisaSkillMeteonicDebris + SkillAirborneStrong, skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_236_B) {
                    if (skill_levels[MarisaLevelGreenSpread] >= 1 && SKILL_ALLOWED(MarisaSkillGreenSpread + SkillAirborne, skill_cancel_blocked_3))
                        START_SKILL(MarisaSkillGreenSpread + SkillAirborne, skill_cancel_blocked_3);
                    if (skill_levels[MarisaLevelNarrowSpark] >= 1 && SKILL_ALLOWED(MarisaSkillNarrowSpark + SkillAirborne, skill_cancel_blocked_3))
                        START_SKILL(MarisaSkillNarrowSpark + SkillAirborne, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(MarisaSkillMeteonicDebris + SkillAirborne, skill_cancel_blocked_3))
                        START_SKILL(MarisaSkillMeteonicDebris + SkillAirborne, skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[MarisaLevelUpSweep] >= 1 && SKILL_ALLOWED(MarisaSkillUpSweep + SkillAirborne, skill_cancel_blocked_0))
                        START_SKILL(MarisaSkillUpSweep + SkillAirborne, skill_cancel_blocked_0);
                    if (skill_levels[MarisaLevelRadialStrike] >= 1 && SKILL_ALLOWED(MarisaSkillRadialStrike + SkillStrong, skill_cancel_blocked_0))
                        START_SKILL(MarisaSkillRadialStrike + SkillStrong, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(MarisaSkillWitchLeyLine, skill_cancel_blocked_0))
                        START_SKILL(MarisaSkillWitchLeyLine, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[MarisaLevelUpSweep] >= 1 && SKILL_ALLOWED(MarisaSkillUpSweep + SkillAirborne, skill_cancel_blocked_0))
                        START_SKILL(MarisaSkillUpSweep + SkillAirborne, skill_cancel_blocked_0);
                    if (skill_levels[MarisaLevelRadialStrike] >= 1 && SKILL_ALLOWED(MarisaSkillRadialStrike, skill_cancel_blocked_0))
                        START_SKILL(MarisaSkillRadialStrike, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(MarisaSkillWitchLeyLine, skill_cancel_blocked_0))
                        START_SKILL(MarisaSkillWitchLeyLine, skill_cancel_blocked_0);
                }
                if ((secondary_command_flags & COMMAND_2N2_C) && skill_levels[MarisaLevelDevildomTorch] == 0 &&
                    skill_levels[MarisaLevelSlot2Form2] == 0 && SKILL_ALLOWED(MarisaSkillGroundStardust + SkillAirborne, skill_cancel_blocked_2))
                    START_SKILL(MarisaSkillGroundStardust + SkillAirborne, skill_cancel_blocked_2);
                if ((secondary_command_flags & COMMAND_2N2_B) && skill_levels[MarisaLevelDevildomTorch] == 0 &&
                    skill_levels[MarisaLevelSlot2Form2] == 0 && SKILL_ALLOWED(MarisaSkillGroundStardust + SkillAirborne, skill_cancel_blocked_2))
                    START_SKILL(MarisaSkillGroundStardust + SkillAirborne, skill_cancel_blocked_2);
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
            if (current_action == FighterGroundDashForward && weather != WEATHER_SPRING_HAZE &&
                input_vertical == 0 && FORWARD)
                ACTION(FighterDashShotB);
            if (PERMITTED) {
                if (DOWN && FORWARD && spirit >= 200 &&
                    window <= lookup_command_gate_value(FighterShot2B))
                    ACTION_MODE(FighterShot2B, MarisaOrbiterShot2B);
                if (DOWN && spirit >= 200 && window <= lookup_command_gate_value(FighterShot2B)) ACTION_MODE(FighterShot2B, MarisaOrbiterShot2B);
                if (input_vertical == 0 && FORWARD) {
                    if (spirit < 200) goto group6fc;
                    if (window <= lookup_command_gate_value(FighterShot6B)) ACTION_MODE(FighterShot6B, MarisaOrbiterShotB);
                }
                if (spirit >= 200 && window <= lookup_command_gate_value(FighterShotB) && PERMITTED) ACTION_MODE(FighterShotB, MarisaOrbiterShotB);
            }
        } else {
            if (PERMITTED) {
                if (DOWN) {
                    if (spirit < 200) goto group6fc;
                    if (window <= lookup_command_gate_value(FighterAirShot2B)) ACTION_MODE(FighterAirShot2B, MarisaOrbiterAirShotB);
                }
                if (spirit >= 200 && window <= lookup_command_gate_value(FighterAirShotB) &&
                    PERMITTED)
                    ACTION_MODE(FighterAirShotB, MarisaOrbiterAirShotB);
            }
        }
    }
    group6fc:
    if ((released_c > 0 && released_c < 3) || static_cast<int>(input_c) == 2 || static_cast<unsigned>(INPUT_SNAPSHOT.buttons[th105::InputButtonC]) > 0) {
        if (SURFACE) {
            if (current_action == FighterGroundDashForward && weather != WEATHER_SPRING_HAZE &&
                input_vertical == 0 && FORWARD)
                ACTION(FighterDashShotC);
            if (!PERMITTED) return;
            if (DOWN && FORWARD && spirit >= 200 && window <= lookup_command_gate_value(FighterShot2C)) {
                if (orbit_lifetime_ticks > 0) set_action(MarisaOrbiterShot2C);
                else set_action(FighterShot2C);
                reset_input_snapshot();
                return;
            }
            if (DOWN && spirit >= 200 && window <= lookup_command_gate_value(FighterShot2C)) {
                if (orbit_lifetime_ticks > 0) set_action(MarisaOrbiterShot2C);
                else set_action(FighterShot2C);
                reset_input_snapshot();
                return;
            }
            if (input_vertical == 0 && FORWARD) {
                if (spirit < 200) return;
                if (window <= lookup_command_gate_value(FighterShot6C)) {
                    if (orbit_lifetime_ticks > 0) ACTION(MarisaOrbiterShotC);
                    ACTION(FighterShot6C);
                }
            }
            if (spirit >= 200 && window <= lookup_command_gate_value(FighterShotC) && PERMITTED) {
                if (orbit_lifetime_ticks > 0) ACTION(MarisaOrbiterShotC);
                ACTION(FighterShotC);
            }
        } else {
            if (PERMITTED) {
                if (input_vertical <= 0) {
                    if (FORWARD && spirit >= 200 && window <= lookup_command_gate_value(FighterAirShot6C)) {
                        if (orbit_lifetime_ticks > 0) ACTION(MarisaOrbiterAirShotC);
                        ACTION(FighterAirShot6C);
                    }
                    if (input_vertical <= 0) goto fallback_air_shot_c;
                }
                if (spirit < 200) return;
                if (window <= lookup_command_gate_value(FighterAirShot2C)) {
                    if (orbit_lifetime_ticks > 0) ACTION(MarisaOrbiterAirShotC);
                    ACTION(FighterAirShot2C);
                }
            }
            fallback_air_shot_c:
            if (spirit >= 200 && window <= lookup_command_gate_value(FighterAirShotC) && PERMITTED) {
                if (orbit_lifetime_ticks > 0) ACTION(MarisaOrbiterAirShotC);
                ACTION(FighterAirShotC);
            }
        }
    }
}

namespace th105 {
#undef ACTION
#undef ACTION_MODE
#undef START_SKILL
#undef FORWARD
#undef DOWN
#undef SKILL_ALLOWED
#undef SKILL_CANCEL_AVAILABLE
#undef PERMITTED
#undef SURFACE
}
