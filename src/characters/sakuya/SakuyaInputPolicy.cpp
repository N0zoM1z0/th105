#include "input/InputButtonIndex.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include "characters/sakuya/SakuyaInputPolicy.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/Collision.hpp"
#include <cmath>
#include "characters/RosterFighters.hpp"
#include "characters/sakuya/SakuyaActions.hpp"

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

void Sakuya::dispatch_input()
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
                    case SakuyaCardKillingDoll: dispatch_spell_card_action(SakuyaSpellKillingDoll, window); return;
                    case SakuyaCardPrivateSquare: dispatch_spell_card_action(SakuyaSpellPrivateSquare, window); return;
                    case SakuyaCardInscribeRedSoul: dispatch_spell_card_action(SakuyaSpellInscribeRedSoul, window); return;
                    case SakuyaCardNightMistMurderer: dispatch_spell_card_action(SakuyaSpellNightMistMurderer, window); return;
                    case SakuyaCardSakuyasWorld: dispatch_spell_card_action(SakuyaSpellSakuyasWorld, window); return;
                    case SakuyaCardSoulSculpture: dispatch_spell_card_action(SakuyaSpellSoulSculpture, window); return;
                    case SakuyaCardSilverBound: dispatch_spell_card_action(SakuyaSpellSilverBound, window); return;
                    case SakuyaCardEternalMeek: dispatch_spell_card_action(SakuyaSpellEternalMeek, window); return;
                    case SakuyaCardLuminesRicochet: dispatch_spell_card_action(SakuyaSpellLuminesRicochet, window); return;
                    case SakuyaCardStopwatch: dispatch_spell_card_action(SakuyaSpellStopwatch, window); return;
                    }
                }
            }
            if (spirit >= 200 && PERMITTED) {
                if (secondary_command_flags & COMMAND_623_C) {
                    if (skill_levels[SakuyaLevelPropellingSilver] >= 1 && SKILL_ALLOWED(SakuyaSkillPropellingSilver + SkillStrong, skill_cancel_blocked_0))
                        START_SKILL(SakuyaSkillPropellingSilver + SkillStrong, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(SakuyaSkillCloseUpMagic + SkillStrong, skill_cancel_blocked_0))
                        START_SKILL(SakuyaSkillCloseUpMagic + SkillStrong, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_623_B) {
                    if (skill_levels[SakuyaLevelPropellingSilver] >= 1 && SKILL_ALLOWED(SakuyaSkillPropellingSilver, skill_cancel_blocked_0))
                        START_SKILL(SakuyaSkillPropellingSilver, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(SakuyaSkillCloseUpMagic, skill_cancel_blocked_0))
                        START_SKILL(SakuyaSkillCloseUpMagic, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_236_C) {
                    if (skill_levels[SakuyaLevelRikenNoKen] >= 1 && SKILL_ALLOWED(SakuyaSkillRikenNoKen + SkillStrong, skill_cancel_blocked_2))
                        START_SKILL(SakuyaSkillRikenNoKen + SkillStrong, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(SakuyaSkillMagicStarSword + SkillStrong, skill_cancel_blocked_2))
                        START_SKILL(SakuyaSkillMagicStarSword + SkillStrong, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_236_B) {
                    if (skill_levels[SakuyaLevelRikenNoKen] >= 1 && SKILL_ALLOWED(SakuyaSkillRikenNoKen, skill_cancel_blocked_2))
                        START_SKILL(SakuyaSkillRikenNoKen, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(SakuyaSkillMagicStarSword, skill_cancel_blocked_2))
                        START_SKILL(SakuyaSkillMagicStarSword, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[SakuyaLevelSquareRicochet] >= 1 && SKILL_ALLOWED(SakuyaSkillSquareRicochet + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL(SakuyaSkillSquareRicochet + SkillStrong, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(SakuyaSkillBounceNoBounce + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL(SakuyaSkillBounceNoBounce + SkillStrong, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[SakuyaLevelSquareRicochet] >= 1 && SKILL_ALLOWED(SakuyaSkillSquareRicochet, skill_cancel_blocked_1))
                        START_SKILL(SakuyaSkillSquareRicochet, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(SakuyaSkillBounceNoBounce, skill_cancel_blocked_1))
                        START_SKILL(SakuyaSkillBounceNoBounce, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_2N2_C) {
                    if (skill_levels[SakuyaLevelPerfectMaid] >= 1 && SKILL_ALLOWED(SakuyaSkillPerfectMaid + SkillStrong, skill_cancel_blocked_3))
                        START_SKILL(SakuyaSkillPerfectMaid + SkillStrong, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(SakuyaSkillVanishingEverything + SkillStrong, skill_cancel_blocked_3))
                        START_SKILL(SakuyaSkillVanishingEverything + SkillStrong, skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_2N2_B) {
                    if (skill_levels[SakuyaLevelPerfectMaid] >= 1 && SKILL_ALLOWED(SakuyaSkillPerfectMaid, skill_cancel_blocked_3))
                        START_SKILL(SakuyaSkillPerfectMaid, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(SakuyaSkillVanishingEverything, skill_cancel_blocked_3))
                        START_SKILL(SakuyaSkillVanishingEverything, skill_cancel_blocked_3);
                }
            }
        } else {
            if (((input_bc > 0 && input_bc < 3) ||
                 static_cast<unsigned>(INPUT_SNAPSHOT.buttons[th105::InputButtonBC]) > 0) &&
                can_afford_hand_entry(0) && window <= 100 && hand[0].record_id >= FighterSpellCardFirst &&
                hand[0].record_id <= FighterSpellCardLast && PERMITTED &&
                hand[0].record_id == SakuyaCardSilverBound) {
                dispatch_spell_card_action(SakuyaSpellSilverBound + SpellAirborne, window);
                return;
            }
            if (spirit >= 200 && PERMITTED) {
                if ((secondary_command_flags & COMMAND_623_C) && skill_levels[SakuyaLevelPropellingSilver] == 0 &&
                    skill_levels[SakuyaLevelSlot0Form2] == 0 && SKILL_ALLOWED(SakuyaSkillCloseUpMagic + SkillAirborneStrong, skill_cancel_blocked_0))
                    START_SKILL(SakuyaSkillCloseUpMagic + SkillAirborneStrong, skill_cancel_blocked_0);
                if ((secondary_command_flags & COMMAND_623_B) && skill_levels[SakuyaLevelPropellingSilver] == 0 &&
                    skill_levels[SakuyaLevelSlot0Form2] == 0 && SKILL_ALLOWED(SakuyaSkillCloseUpMagic + SkillAirborne, skill_cancel_blocked_0))
                    START_SKILL(SakuyaSkillCloseUpMagic + SkillAirborne, skill_cancel_blocked_0);
                if (secondary_command_flags & COMMAND_236_C) {
                    if (skill_levels[SakuyaLevelRikenNoKen] >= 1 && SKILL_ALLOWED(SakuyaSkillRikenNoKen + SkillAirborneStrong, skill_cancel_blocked_2))
                        START_SKILL(SakuyaSkillRikenNoKen + SkillAirborneStrong, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(SakuyaSkillMagicStarSword + SkillAirborneStrong, skill_cancel_blocked_2))
                        START_SKILL(SakuyaSkillMagicStarSword + SkillAirborneStrong, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_236_B) {
                    if (skill_levels[SakuyaLevelRikenNoKen] >= 1 && SKILL_ALLOWED(SakuyaSkillRikenNoKen + SkillAirborne, skill_cancel_blocked_2))
                        START_SKILL(SakuyaSkillRikenNoKen + SkillAirborne, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(SakuyaSkillMagicStarSword + SkillAirborne, skill_cancel_blocked_2))
                        START_SKILL(SakuyaSkillMagicStarSword + SkillAirborne, skill_cancel_blocked_2);
                }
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
                if (DOWN && FORWARD && spirit >= 200 && window <= lookup_command_gate_value(FighterShot2B)) ACTION(FighterShot2B);
                if (DOWN && spirit >= 200 && window <= lookup_command_gate_value(FighterShot2B)) ACTION(FighterShot2B);
                if (input_vertical == 0 && FORWARD) {
                    if (spirit < 200) goto group6fc;
                    if (window <= lookup_command_gate_value(FighterShotB)) ACTION(FighterShotB);
                }
                if (spirit >= 200 && window <= lookup_command_gate_value(FighterShotB) && PERMITTED) ACTION(FighterShotB);
            }
        } else {
            if (PERMITTED) {
                if (input_vertical == 0 && FORWARD && spirit >= 200 &&
                    window <= lookup_command_gate_value(FighterAirShotB))
                    ACTION(FighterAirShotB);
                if (DOWN) {
                    if (spirit < 200) goto group6fc;
                    if (window <= lookup_command_gate_value(FighterAirShot2B)) ACTION(FighterAirShot2B);
                }
                if (spirit >= 200 && window <= lookup_command_gate_value(FighterAirShotB) && PERMITTED) ACTION(FighterAirShotB);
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
#undef FORWARD
#undef DOWN
#undef SKILL_ALLOWED
#undef SKILL_CANCEL_AVAILABLE
#undef PERMITTED
#undef SURFACE
}
