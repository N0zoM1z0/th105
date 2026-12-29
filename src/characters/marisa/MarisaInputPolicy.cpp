#include "input/InputButtonIndex.hpp"
#include "battle/spell/Spell.hpp"
#include "characters/marisa/MarisaInputPolicy.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/Collision.hpp"
#include <cmath>
#include "characters/RosterFighters.hpp"
#include "characters/marisa/MarisaActions.hpp"
#include "characters/InputPolicyMacros.hpp"

using namespace th105;
namespace th105 {
#define START_ACTION_KEEPING_ORBIT(key, extra) \
    {                                          \
        set_action(key);                       \
        if (orbit_lifetime_ticks > 0)          \
            set_action(extra);                 \
        reset_input_snapshot();                \
        return;                                \
    }
} // namespace th105

void Marisa::choose_input_action()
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
            if (((input_bc > 0 && input_bc < 3) || previous_input.buttons[InputButtonBC] > 0) &&
                can_afford_hand_card(0)) {
                if (try_use_skill_or_system_card(window))
                    return;
                if (window <= 100 && hand[0].record_id >= FighterSpellCardFirst &&
                    hand[0].record_id <= FighterSpellCardLast && CANCEL_BY_HIT_ALLOWED) {
                    switch (hand[0].record_id) {
                    case MarisaCardMasterSpark:
                        start_spell_card(MarisaSpellMasterSpark, window);
                        return;
                    case MarisaCardUnlisted201:
                        start_spell_card(MarisaSpellUnlisted201, window);
                        return;
                    case MarisaCardFinalSpark:
                        start_spell_card(MarisaSpellFinalSpark, window);
                        return;
                    case MarisaCardDragonMeteor:
                        start_spell_card(MarisaSpellDragonMeteor, window);
                        return;
                    case MarisaCardUnlisted204:
                        start_spell_card(MarisaSpellUnlisted204, window);
                        return;
                    case MarisaCardStardustReverie:
                        start_spell_card(MarisaSpellStardustReverie, window);
                        return;
                    case MarisaCardEscapeVelocity:
                        start_spell_card(MarisaSpellEscapeVelocity, window);
                        return;
                    case MarisaCardBlazingStar:
                        start_spell_card(MarisaSpellBlazingStar, window);
                        return;
                    case MarisaCardMeteonicShower:
                        start_spell_card(MarisaSpellMeteonicShower, window);
                        return;
                    case MarisaCardUnlisted209:
                        start_spell_card(MarisaSpellUnlisted209, window);
                        return;
                    case MarisaCardUnlisted210:
                        start_spell_card(MarisaSpellUnlisted210, window);
                        return;
                    case MarisaCardLuminousStrike:
                        start_spell_card(MarisaSpellLuminousStrike, window);
                        return;
                    case MarisaCardUnlisted212:
                        start_spell_card(MarisaSpellUnlisted212, window);
                        return;
                    case MarisaCardUnlisted213:
                        start_spell_card(MarisaSpellUnlisted213, window);
                        return;
                    case MarisaCardUnlisted214:
                        start_spell_card(MarisaSpellUnlisted214, window);
                        return;
                    case MarisaCardOrrerysSun:
                        start_spell_card(SUMMON_ORBITERS, window);
                        return;
                    case MarisaCardUnlisted216:
                        start_spell_card(MarisaSpellUnlisted216, window);
                        return;
                    case MarisaCardUnlisted217:
                        start_spell_card(MarisaSpellUnlisted217, window);
                        return;
                    case MarisaCardUnlisted218:
                        start_spell_card(MarisaSpellUnlisted218, window);
                        return;
                    case MarisaCardFruitfulMasterSpark:
                        start_spell_card(MarisaSpellFruitfulMasterSpark, window);
                        return;
                    }
                }
            }
            if (spirit >= 200 && CANCEL_BY_HIT_ALLOWED) {
                if (secondary_command_flags & COMMAND_623_C) {
                    if (skill_levels[MarisaLevelStellarMissile] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillStellarMissile + SkillStrong,
                                      skill_cancel_blocked_1))
                        START_SKILL_UPRIGHT(MarisaSkillStellarMissile + SkillStrong,
                                            skill_cancel_blocked_1);
                    if (skill_levels[MarisaLevelBaskySweeper] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillBaskySweeper + SkillStrong,
                                      skill_cancel_blocked_1))
                        START_SKILL_UPRIGHT(MarisaSkillBaskySweeper + SkillStrong,
                                            skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(MarisaSkillMiasmaSweep + SkillStrong, skill_cancel_blocked_1))
                        START_SKILL_UPRIGHT(MarisaSkillMiasmaSweep + SkillStrong,
                                            skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_623_B) {
                    if (skill_levels[MarisaLevelStellarMissile] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillStellarMissile, skill_cancel_blocked_1))
                        START_SKILL_UPRIGHT(MarisaSkillStellarMissile, skill_cancel_blocked_1);
                    if (skill_levels[MarisaLevelBaskySweeper] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillBaskySweeper, skill_cancel_blocked_1))
                        START_SKILL_UPRIGHT(MarisaSkillBaskySweeper, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(MarisaSkillMiasmaSweep, skill_cancel_blocked_1))
                        START_SKILL_UPRIGHT(MarisaSkillMiasmaSweep, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_236_C) {
                    if (skill_levels[MarisaLevelGreenSpread] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillGreenSpread + SkillStrong, skill_cancel_blocked_3))
                        START_SKILL_UPRIGHT(MarisaSkillGreenSpread + SkillStrong,
                                            skill_cancel_blocked_3);
                    if (skill_levels[MarisaLevelNarrowSpark] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillNarrowSpark + SkillStrong, skill_cancel_blocked_3))
                        START_SKILL_UPRIGHT(MarisaSkillNarrowSpark + SkillStrong,
                                            skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(MarisaSkillMeteonicDebris + SkillStrong,
                                      skill_cancel_blocked_3))
                        START_SKILL_UPRIGHT(MarisaSkillMeteonicDebris + SkillStrong,
                                            skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_236_B) {
                    if (skill_levels[MarisaLevelGreenSpread] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillGreenSpread, skill_cancel_blocked_3))
                        START_SKILL_UPRIGHT(MarisaSkillGreenSpread, skill_cancel_blocked_3);
                    if (skill_levels[MarisaLevelNarrowSpark] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillNarrowSpark, skill_cancel_blocked_3))
                        START_SKILL_UPRIGHT(MarisaSkillNarrowSpark, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(MarisaSkillMeteonicDebris, skill_cancel_blocked_3))
                        START_SKILL_UPRIGHT(MarisaSkillMeteonicDebris, skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[MarisaLevelUpSweep] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillUpSweep, skill_cancel_blocked_0))
                        START_SKILL_UPRIGHT(MarisaSkillUpSweep, skill_cancel_blocked_0);
                    if (skill_levels[MarisaLevelRadialStrike] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillRadialStrike + SkillStrong,
                                      skill_cancel_blocked_0))
                        START_SKILL_UPRIGHT(MarisaSkillRadialStrike + SkillStrong,
                                            skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(MarisaSkillWitchLeyLine, skill_cancel_blocked_0))
                        START_SKILL_UPRIGHT(MarisaSkillWitchLeyLine, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[MarisaLevelUpSweep] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillUpSweep, skill_cancel_blocked_0))
                        START_SKILL_UPRIGHT(MarisaSkillUpSweep, skill_cancel_blocked_0);
                    if (skill_levels[MarisaLevelRadialStrike] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillRadialStrike, skill_cancel_blocked_0))
                        START_SKILL_UPRIGHT(MarisaSkillRadialStrike, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(MarisaSkillWitchLeyLine, skill_cancel_blocked_0))
                        START_SKILL_UPRIGHT(MarisaSkillWitchLeyLine, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_2N2_C) {
                    if (skill_levels[MarisaLevelSlot2Form2] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillSlot2Form2 + SkillStrong, skill_cancel_blocked_2))
                        START_SKILL_UPRIGHT(MarisaSkillSlot2Form2 + SkillStrong,
                                            skill_cancel_blocked_2);
                    if (skill_levels[MarisaLevelDevildomTorch] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillDevildomTorch, skill_cancel_blocked_2))
                        START_SKILL_UPRIGHT(MarisaSkillDevildomTorch, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(MarisaSkillGroundStardust + SkillStrong,
                                      skill_cancel_blocked_2))
                        START_SKILL_UPRIGHT(MarisaSkillGroundStardust + SkillStrong,
                                            skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_2N2_B) {
                    if (skill_levels[MarisaLevelSlot2Form2] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillSlot2Form2, skill_cancel_blocked_2))
                        START_SKILL_UPRIGHT(MarisaSkillSlot2Form2, skill_cancel_blocked_2);
                    if (skill_levels[MarisaLevelDevildomTorch] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillDevildomTorch, skill_cancel_blocked_2))
                        START_SKILL_UPRIGHT(MarisaSkillDevildomTorch, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(MarisaSkillGroundStardust, skill_cancel_blocked_2))
                        START_SKILL_UPRIGHT(MarisaSkillGroundStardust, skill_cancel_blocked_2);
                }
            }
        } else {
            if (((input_bc > 0 && input_bc < 3) || previous_input.buttons[InputButtonBC] > 0) &&
                can_afford_hand_card(0) && window <= 100 &&
                hand[0].record_id >= FighterSpellCardFirst &&
                hand[0].record_id <= FighterSpellCardLast && CANCEL_BY_HIT_ALLOWED) {
                switch (hand[0].record_id) {
                case MarisaCardDragonMeteor:
                    start_spell_card(MarisaSpellDragonMeteor, window);
                    return;
                case MarisaCardStardustReverie:
                    start_spell_card(MarisaSpellStardustReverie, window);
                    return;
                case MarisaCardBlazingStar:
                    start_spell_card(MarisaSpellBlazingStar, window);
                    return;
                case MarisaCardMeteonicShower:
                    start_spell_card(MarisaSpellMeteonicShower + SpellAirborne, window);
                    return;
                }
            }
            if (spirit >= 200 && CANCEL_BY_HIT_ALLOWED) {
                if (secondary_command_flags & COMMAND_236_C) {
                    if (skill_levels[MarisaLevelGreenSpread] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillGreenSpread + SkillAirborneStrong,
                                      skill_cancel_blocked_3))
                        START_SKILL_UPRIGHT(MarisaSkillGreenSpread + SkillAirborneStrong,
                                            skill_cancel_blocked_3);
                    if (skill_levels[MarisaLevelNarrowSpark] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillNarrowSpark + SkillAirborneStrong,
                                      skill_cancel_blocked_3))
                        START_SKILL_UPRIGHT(MarisaSkillNarrowSpark + SkillAirborneStrong,
                                            skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(MarisaSkillMeteonicDebris + SkillAirborneStrong,
                                      skill_cancel_blocked_3))
                        START_SKILL_UPRIGHT(MarisaSkillMeteonicDebris + SkillAirborneStrong,
                                            skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_236_B) {
                    if (skill_levels[MarisaLevelGreenSpread] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillGreenSpread + SkillAirborne,
                                      skill_cancel_blocked_3))
                        START_SKILL_UPRIGHT(MarisaSkillGreenSpread + SkillAirborne,
                                            skill_cancel_blocked_3);
                    if (skill_levels[MarisaLevelNarrowSpark] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillNarrowSpark + SkillAirborne,
                                      skill_cancel_blocked_3))
                        START_SKILL_UPRIGHT(MarisaSkillNarrowSpark + SkillAirborne,
                                            skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(MarisaSkillMeteonicDebris + SkillAirborne,
                                      skill_cancel_blocked_3))
                        START_SKILL_UPRIGHT(MarisaSkillMeteonicDebris + SkillAirborne,
                                            skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[MarisaLevelUpSweep] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillUpSweep + SkillAirborne, skill_cancel_blocked_0))
                        START_SKILL_UPRIGHT(MarisaSkillUpSweep + SkillAirborne,
                                            skill_cancel_blocked_0);
                    if (skill_levels[MarisaLevelRadialStrike] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillRadialStrike + SkillStrong,
                                      skill_cancel_blocked_0))
                        START_SKILL_UPRIGHT(MarisaSkillRadialStrike + SkillStrong,
                                            skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(MarisaSkillWitchLeyLine, skill_cancel_blocked_0))
                        START_SKILL_UPRIGHT(MarisaSkillWitchLeyLine, skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[MarisaLevelUpSweep] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillUpSweep + SkillAirborne, skill_cancel_blocked_0))
                        START_SKILL_UPRIGHT(MarisaSkillUpSweep + SkillAirborne,
                                            skill_cancel_blocked_0);
                    if (skill_levels[MarisaLevelRadialStrike] >= 1 &&
                        SKILL_ALLOWED(MarisaSkillRadialStrike, skill_cancel_blocked_0))
                        START_SKILL_UPRIGHT(MarisaSkillRadialStrike, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(MarisaSkillWitchLeyLine, skill_cancel_blocked_0))
                        START_SKILL_UPRIGHT(MarisaSkillWitchLeyLine, skill_cancel_blocked_0);
                }
                if ((secondary_command_flags & COMMAND_2N2_C) &&
                    skill_levels[MarisaLevelDevildomTorch] == 0 &&
                    skill_levels[MarisaLevelSlot2Form2] == 0 &&
                    SKILL_ALLOWED(MarisaSkillGroundStardust + SkillAirborne,
                                  skill_cancel_blocked_2))
                    START_SKILL_UPRIGHT(MarisaSkillGroundStardust + SkillAirborne,
                                        skill_cancel_blocked_2);
                if ((secondary_command_flags & COMMAND_2N2_B) &&
                    skill_levels[MarisaLevelDevildomTorch] == 0 &&
                    skill_levels[MarisaLevelSlot2Form2] == 0 &&
                    SKILL_ALLOWED(MarisaSkillGroundStardust + SkillAirborne,
                                  skill_cancel_blocked_2))
                    START_SKILL_UPRIGHT(MarisaSkillGroundStardust + SkillAirborne,
                                        skill_cancel_blocked_2);
            }
        }
    }

    if (weather != WEATHER_SPRING_HAZE && ((released_a > 0 && released_a < 3) || input_a == 2 ||
                                           previous_input.buttons[InputButtonA] > 0)) {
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
                attack_state.collision_result != CollisionReversalContact) {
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
        previous_input.buttons[InputButtonB] > 0) {
        if (ON_SURFACE) {
            if (current_action == FighterGroundDashForward && weather != WEATHER_SPRING_HAZE &&
                input_vertical == 0 && FORWARD_HELD)
                START_ACTION(FighterDashShotB);
            if (CANCEL_BY_HIT_ALLOWED) {
                if (DOWN_HELD && FORWARD_HELD && spirit >= 200 &&
                    window <= cancel_window_of(FighterShot2B))
                    START_ACTION_KEEPING_ORBIT(FighterShot2B, MarisaOrbiterShot2B);
                if (DOWN_HELD && spirit >= 200 && window <= cancel_window_of(FighterShot2B))
                    START_ACTION_KEEPING_ORBIT(FighterShot2B, MarisaOrbiterShot2B);
                if (input_vertical == 0 && FORWARD_HELD) {
                    if (spirit < 200)
                        goto c_button_inputs;
                    if (window <= cancel_window_of(FighterShot6B))
                        START_ACTION_KEEPING_ORBIT(FighterShot6B, MarisaOrbiterShotB);
                }
                if (spirit >= 200 && window <= cancel_window_of(FighterShotB) &&
                    CANCEL_BY_HIT_ALLOWED)
                    START_ACTION_KEEPING_ORBIT(FighterShotB, MarisaOrbiterShotB);
            }
        } else {
            if (CANCEL_BY_HIT_ALLOWED) {
                if (DOWN_HELD) {
                    if (spirit < 200)
                        goto c_button_inputs;
                    if (window <= cancel_window_of(FighterAirShot2B))
                        START_ACTION_KEEPING_ORBIT(FighterAirShot2B, MarisaOrbiterAirShotB);
                }
                if (spirit >= 200 && window <= cancel_window_of(FighterAirShotB) &&
                    CANCEL_BY_HIT_ALLOWED)
                    START_ACTION_KEEPING_ORBIT(FighterAirShotB, MarisaOrbiterAirShotB);
            }
        }
    }
c_button_inputs:
    if ((released_c > 0 && released_c < 3) || input_c == 2 ||
        previous_input.buttons[InputButtonC] > 0) {
        if (ON_SURFACE) {
            if (current_action == FighterGroundDashForward && weather != WEATHER_SPRING_HAZE &&
                input_vertical == 0 && FORWARD_HELD)
                START_ACTION(FighterDashShotC);
            if (!CANCEL_BY_HIT_ALLOWED)
                return;
            if (DOWN_HELD && FORWARD_HELD && spirit >= 200 &&
                window <= cancel_window_of(FighterShot2C)) {
                if (orbit_lifetime_ticks > 0)
                    set_action(MarisaOrbiterShot2C);
                else
                    set_action(FighterShot2C);
                reset_input_snapshot();
                return;
            }
            if (DOWN_HELD && spirit >= 200 && window <= cancel_window_of(FighterShot2C)) {
                if (orbit_lifetime_ticks > 0)
                    set_action(MarisaOrbiterShot2C);
                else
                    set_action(FighterShot2C);
                reset_input_snapshot();
                return;
            }
            if (input_vertical == 0 && FORWARD_HELD) {
                if (spirit < 200)
                    return;
                if (window <= cancel_window_of(FighterShot6C)) {
                    if (orbit_lifetime_ticks > 0)
                        START_ACTION(MarisaOrbiterShotC);
                    START_ACTION(FighterShot6C);
                }
            }
            if (spirit >= 200 && window <= cancel_window_of(FighterShotC) &&
                CANCEL_BY_HIT_ALLOWED) {
                if (orbit_lifetime_ticks > 0)
                    START_ACTION(MarisaOrbiterShotC);
                START_ACTION(FighterShotC);
            }
        } else {
            if (CANCEL_BY_HIT_ALLOWED) {
                if (input_vertical <= 0) {
                    if (FORWARD_HELD && spirit >= 200 &&
                        window <= cancel_window_of(FighterAirShot6C)) {
                        if (orbit_lifetime_ticks > 0)
                            START_ACTION(MarisaOrbiterAirShotC);
                        START_ACTION(FighterAirShot6C);
                    }
                    if (input_vertical <= 0)
                        goto fallback_air_shot_c;
                }
                if (spirit < 200)
                    return;
                if (window <= cancel_window_of(FighterAirShot2C)) {
                    if (orbit_lifetime_ticks > 0)
                        START_ACTION(MarisaOrbiterAirShotC);
                    START_ACTION(FighterAirShot2C);
                }
            }
        fallback_air_shot_c:
            if (spirit >= 200 && window <= cancel_window_of(FighterAirShotC) &&
                CANCEL_BY_HIT_ALLOWED) {
                if (orbit_lifetime_ticks > 0)
                    START_ACTION(MarisaOrbiterAirShotC);
                START_ACTION(FighterAirShotC);
            }
        }
    }
}

namespace th105 {
#undef START_ACTION_KEEPING_ORBIT
}
