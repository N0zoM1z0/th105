#include "input/InputButtonIndex.hpp"
#include "battle/spell/Spell.hpp"
#include "characters/yukari/YukariInputPolicy.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/Collision.hpp"
#include <cmath>
#include "characters/RosterFighters.hpp"
#include "characters/yukari/YukariActions.hpp"
#include "characters/InputPolicyMacros.hpp"

using namespace th105;
namespace th105 {
#define START_SKILL_UPRIGHT(key, cancel_blocked)  \
    {                                             \
        cancel_blocked = 1;                       \
        reset_input_history(this);                \
        if (window >= ComboCancelWindowThreshold) \
            combo_modifiers |= ComboSkillCancel;  \
        rotation_z = 0.0f;                        \
        set_action(key);                          \
        return;                                   \
    }
#define START_ACTION_UPRIGHT(key) \
    {                             \
        rotation_z = 0.0f;        \
        set_action(key);          \
        reset_input_snapshot();   \
        return;                   \
    }
} // namespace th105

void Yukari::dispatch_input()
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
                    case YukariCardShijuuKekkai:
                        dispatch_spell_card_action(YukariSpellShijuuKekkai, window);
                        return;
                    case YukariCardRanYakumo:
                        dispatch_spell_card_action(YukariSpellRanYakumo, window);
                        return;
                    case YukariCardDimensionBoundary:
                        dispatch_spell_card_action(YukariSpellDimensionBoundary, window);
                        return;
                    case YukariCardCharmingShijuuKekkai:
                        dispatch_spell_card_action(YukariSpellCharmingShijuuKekkai, window);
                        return;
                    case YukariCardChen:
                        dispatch_spell_card_action(YukariSpellChen, window);
                        return;
                    case YukariCardKyakkanKekkai:
                        dispatch_spell_card_action(YukariSpellKyakkanKekkai, window);
                        return;
                    case YukariCardHikouchuuNest:
                        dispatch_spell_card_action(YukariSpellHikouchuuNest, window);
                        return;
                    case YukariCardAddictiveBait:
                        dispatch_spell_card_action(YukariSpellAddictiveBait, window);
                        return;
                    case YukariCardAbandonedStation:
                        dispatch_spell_card_action(YukariSpellAbandonedStation, window);
                        return;
                    }
                }
            }
            if (spirit >= 200 && CANCEL_BY_HIT_ALLOWED) {
                if (secondary_command_flags & COMMAND_421_C) {
                    if (skill_levels[YukariLevelNikutaiBunkaiKi] >= 1 &&
                        SKILL_ALLOWED(YukariSkillNikutaiBunkaiKi + SkillStrong,
                                      skill_cancel_blocked_3))
                        START_SKILL_UPRIGHT(YukariSkillNikutaiBunkaiKi + SkillStrong,
                                            skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(YukariSkillGensouKyousouAna + SkillStrong,
                                      skill_cancel_blocked_3))
                        START_SKILL_UPRIGHT(YukariSkillGensouKyousouAna + SkillStrong,
                                            skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_421_B) {
                    if (skill_levels[YukariLevelNikutaiBunkaiKi] >= 1 &&
                        SKILL_ALLOWED(YukariSkillNikutaiBunkaiKi, skill_cancel_blocked_3))
                        START_SKILL_UPRIGHT(YukariSkillNikutaiBunkaiKi, skill_cancel_blocked_3);
                    if (SKILL_ALLOWED(YukariSkillGensouKyousouAna, skill_cancel_blocked_3))
                        START_SKILL_UPRIGHT(YukariSkillGensouKyousouAna, skill_cancel_blocked_3);
                }
                if (secondary_command_flags & COMMAND_623_C) {
                    if (skill_levels[YukariLevelGensouManjiGasa] >= 1 &&
                        SKILL_ALLOWED(YukariSkillGensouManjiGasa + SkillStrong,
                                      skill_cancel_blocked_1))
                        START_SKILL_UPRIGHT(YukariSkillGensouManjiGasa + SkillStrong,
                                            skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(YukariSkillZenjiYouchou + SkillStrong,
                                      skill_cancel_blocked_1))
                        START_SKILL_UPRIGHT(YukariSkillZenjiYouchou + SkillStrong,
                                            skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_623_B) {
                    if (skill_levels[YukariLevelGensouManjiGasa] >= 1 &&
                        SKILL_ALLOWED(YukariSkillGensouManjiGasa, skill_cancel_blocked_1))
                        START_SKILL_UPRIGHT(YukariSkillGensouManjiGasa, skill_cancel_blocked_1);
                    if (SKILL_ALLOWED(YukariSkillZenjiYouchou, skill_cancel_blocked_1))
                        START_SKILL_UPRIGHT(YukariSkillZenjiYouchou, skill_cancel_blocked_1);
                }
                if (secondary_command_flags & COMMAND_214_C) {
                    if (skill_levels[YukariLevelMatterAntimatterUniverse] >= 1 &&
                        SKILL_ALLOWED(CAST_PAIRED_ORB_C, skill_cancel_blocked_2))
                        START_SKILL_UPRIGHT(CAST_PAIRED_ORB_C, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(OPEN_RELEASE_GAP, skill_cancel_blocked_2))
                        START_SKILL_UPRIGHT(OPEN_RELEASE_GAP, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_214_B) {
                    if (skill_levels[YukariLevelMatterAntimatterUniverse] >= 1 &&
                        SKILL_ALLOWED(CAST_PAIRED_ORB_B, skill_cancel_blocked_2))
                        START_SKILL_UPRIGHT(CAST_PAIRED_ORB_B, skill_cancel_blocked_2);
                    if (SKILL_ALLOWED(OPEN_CAPTURE_GAP, skill_cancel_blocked_2))
                        START_SKILL_UPRIGHT(OPEN_CAPTURE_GAP, skill_cancel_blocked_2);
                }
                if (secondary_command_flags & COMMAND_236_C) {
                    if (skill_levels[YukariLevelMiwakuNoEsa] >= 1 &&
                        SKILL_ALLOWED(YukariSkillMiwakuNoEsa + SkillStrong, skill_cancel_blocked_0))
                        START_SKILL_UPRIGHT(YukariSkillMiwakuNoEsa + SkillStrong,
                                            skill_cancel_blocked_0);
                    if (skill_levels[YukariLevelItarutokoroSeizan] >= 1 &&
                        SKILL_ALLOWED(YukariSkillItarutokoroSeizan, skill_cancel_blocked_0))
                        START_SKILL_UPRIGHT(YukariSkillItarutokoroSeizan, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(YukariSkillTamatebako, skill_cancel_blocked_0))
                        START_SKILL_UPRIGHT(YukariSkillTamatebako + SkillStrong,
                                            skill_cancel_blocked_0);
                }
                if (secondary_command_flags & COMMAND_236_B) {
                    if (skill_levels[YukariLevelMiwakuNoEsa] >= 1 &&
                        SKILL_ALLOWED(YukariSkillMiwakuNoEsa, skill_cancel_blocked_0))
                        START_SKILL_UPRIGHT(YukariSkillMiwakuNoEsa, skill_cancel_blocked_0);
                    if (skill_levels[YukariLevelItarutokoroSeizan] >= 1 &&
                        SKILL_ALLOWED(YukariSkillItarutokoroSeizan, skill_cancel_blocked_0))
                        START_SKILL_UPRIGHT(YukariSkillItarutokoroSeizan, skill_cancel_blocked_0);
                    if (SKILL_ALLOWED(YukariSkillTamatebako, skill_cancel_blocked_0))
                        START_SKILL_UPRIGHT(YukariSkillTamatebako, skill_cancel_blocked_0);
                }
            }
        } else {
            if (((input_bc > 0 && input_bc < 3) ||
                 previous_input.buttons[th105::InputButtonBC] > 0) &&
                can_afford_hand_entry(0) && window <= 100 &&
                hand[0].record_id >= FighterSpellCardFirst &&
                hand[0].record_id <= FighterSpellCardLast && CANCEL_BY_HIT_ALLOWED &&
                hand[0].record_id == YukariCardHikouchuuNest) {
                dispatch_spell_card_action(YukariSpellHikouchuuNest + SpellAirborne, window);
                return;
            }
            if (spirit >= 200 && CANCEL_BY_HIT_ALLOWED) {
                if ((secondary_command_flags & COMMAND_421_C) &&
                    skill_levels[YukariLevelNikutaiBunkaiKi] == 0 &&
                    skill_levels[YukariLevelSlot3Form2] == 0 &&
                    SKILL_ALLOWED(YukariSkillGensouKyousouAna + SkillAirborneStrong,
                                  skill_cancel_blocked_3))
                    START_SKILL_UPRIGHT(YukariSkillGensouKyousouAna + SkillAirborneStrong,
                                        skill_cancel_blocked_3);
                if ((secondary_command_flags & COMMAND_421_B) &&
                    skill_levels[YukariLevelNikutaiBunkaiKi] == 0 &&
                    skill_levels[YukariLevelSlot3Form2] == 0 &&
                    SKILL_ALLOWED(YukariSkillGensouKyousouAna + SkillAirborne,
                                  skill_cancel_blocked_3))
                    START_SKILL_UPRIGHT(YukariSkillGensouKyousouAna + SkillAirborne,
                                        skill_cancel_blocked_3);
                if ((secondary_command_flags & COMMAND_214_C) &&
                    skill_levels[YukariLevelMatterAntimatterUniverse] >= 1 &&
                    SKILL_ALLOWED(CAST_PAIRED_ORB_C, skill_cancel_blocked_2))
                    START_SKILL_UPRIGHT(CAST_AIR_PAIRED_ORB_C, skill_cancel_blocked_2);
                if ((secondary_command_flags & COMMAND_214_B) &&
                    skill_levels[YukariLevelMatterAntimatterUniverse] >= 1 &&
                    SKILL_ALLOWED(CAST_PAIRED_ORB_B, skill_cancel_blocked_2))
                    START_SKILL_UPRIGHT(CAST_AIR_PAIRED_ORB_B, skill_cancel_blocked_2);
                if ((secondary_command_flags & COMMAND_236_C) &&
                    skill_levels[YukariLevelItarutokoroSeizan] == 0 &&
                    skill_levels[YukariLevelMiwakuNoEsa] == 0 &&
                    SKILL_ALLOWED(YukariSkillTamatebako, skill_cancel_blocked_0))
                    START_SKILL_UPRIGHT(YukariSkillTamatebako + SkillAirborneStrong,
                                        skill_cancel_blocked_0);
                if ((secondary_command_flags & COMMAND_236_B) &&
                    skill_levels[YukariLevelItarutokoroSeizan] == 0 &&
                    skill_levels[YukariLevelMiwakuNoEsa] == 0 &&
                    SKILL_ALLOWED(YukariSkillTamatebako, skill_cancel_blocked_0))
                    START_SKILL_UPRIGHT(YukariSkillTamatebako + SkillAirborne,
                                        skill_cancel_blocked_0);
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
                    START_ACTION_UPRIGHT(FighterAttack3A);
                if (DOWN_HELD && (window <= lookup_command_gate_value(FighterAttack2A) ||
                                  current_action == FighterAttack2A))
                    START_ACTION_UPRIGHT(FighterAttack2A);
                if (input_vertical == 0 && FORWARD_HELD &&
                    window <= lookup_command_gate_value(FighterAttack6A))
                    START_ACTION_UPRIGHT(FighterAttack6A);
            }
            if (current_action > FighterHitCancelOnlyFirst - 1 &&
                attack_state.collision_result != 0 &&
                attack_state.collision_result != th105::CollisionReversalContact) {
                if (current_action == FighterAttackAAA)
                    START_ACTION_UPRIGHT(FighterAttackAAAA);
                if (current_action == FighterAttackAA)
                    START_ACTION_UPRIGHT(FighterAttackAAA);
                if (current_action == FighterAttackA)
                    START_ACTION_UPRIGHT(FighterAttackAA);
            }
            float const delta = position_x - attack_state.opponent->position_x;
            float const distance = std::fabs(delta);
            if (distance > 120.0 && window <= lookup_command_gate_value(FighterAttackFarA) &&
                CANCEL_BY_HIT_ALLOWED)
                START_ACTION_UPRIGHT(FighterAttackFarA);
            if (window <= lookup_command_gate_value(FighterAttackA) && CANCEL_BY_HIT_ALLOWED)
                START_ACTION_UPRIGHT(FighterAttackA);
        } else {
            if (CANCEL_BY_HIT_ALLOWED) {
                if ((input_vertical < 0 || previous_input.vertical < 0) &&
                    facing * input_horizontal == 0 &&
                    window <= lookup_command_gate_value(FighterAirAttack8A))
                    START_ACTION_UPRIGHT(FighterAirAttack8A);
                if (DOWN_HELD && window <= lookup_command_gate_value(FighterAirAttack2A))
                    START_ACTION_UPRIGHT(FighterAirAttack2A);
                if (input_vertical == 0 && FORWARD_HELD &&
                    window <= lookup_command_gate_value(FighterAirAttack6A))
                    START_ACTION_UPRIGHT(FighterAirAttack6A);
                if (window <= lookup_command_gate_value(FighterAirAttackA) && CANCEL_BY_HIT_ALLOWED)
                    START_ACTION_UPRIGHT(FighterAirAttackA);
            }
        }
    }
    if ((released_b > 0 && released_b < 3) || input_b == 2 ||
        previous_input.buttons[th105::InputButtonB] > 0) {
        if (ON_SURFACE) {
            if (current_action == FighterGroundDashForward && weather != WEATHER_SPRING_HAZE &&
                input_vertical == 0 && FORWARD_HELD &&
                window <= lookup_command_gate_value(FighterDashShotB))
                START_ACTION_UPRIGHT(FighterDashShotB);
            if (CANCEL_BY_HIT_ALLOWED) {
                if (DOWN_HELD && FORWARD_HELD &&
                    window <= lookup_command_gate_value(FighterShot2B) && spirit >= 200)
                    START_ACTION_UPRIGHT(FighterShot2B);
                if (DOWN_HELD && window <= lookup_command_gate_value(FighterShot2B) &&
                    spirit >= 200)
                    START_ACTION_UPRIGHT(FighterShot2B);
                if (input_vertical == 0 && FORWARD_HELD &&
                    window <= lookup_command_gate_value(FighterShotB) && spirit >= 200)
                    START_ACTION_UPRIGHT(FighterShotB);
                if (window <= lookup_command_gate_value(FighterShotB) && spirit >= 200 &&
                    CANCEL_BY_HIT_ALLOWED)
                    START_ACTION_UPRIGHT(FighterShotB);
            }
        } else {
            if (CANCEL_BY_HIT_ALLOWED) {
                if (DOWN_HELD && window <= lookup_command_gate_value(FighterAirShot2B) &&
                    spirit >= 200)
                    START_ACTION_UPRIGHT(FighterAirShot2B);
                if (window <= lookup_command_gate_value(FighterAirShotB) && spirit >= 200 &&
                    CANCEL_BY_HIT_ALLOWED)
                    START_ACTION_UPRIGHT(FighterAirShotB);
            }
        }
    }
    if ((released_c > 0 && released_c < 3) || input_c == 2 ||
        previous_input.buttons[th105::InputButtonC] > 0) {
        if (ON_SURFACE) {
            if (current_action == FighterGroundDashForward && weather != WEATHER_SPRING_HAZE &&
                input_vertical == 0 && FORWARD_HELD &&
                window <= lookup_command_gate_value(FighterDashShotC))
                START_ACTION_UPRIGHT(FighterDashShotC);
            if (spirit < 200)
                return;
            if (!CANCEL_BY_HIT_ALLOWED)
                return;
            if (DOWN_HELD && FORWARD_HELD && window <= lookup_command_gate_value(FighterShot2C))
                START_ACTION_UPRIGHT(FighterShot2C);
            if (DOWN_HELD && window <= lookup_command_gate_value(FighterShot2C))
                START_ACTION_UPRIGHT(FighterShot2C);
            if (input_vertical == 0 && FORWARD_HELD &&
                window <= lookup_command_gate_value(FighterShot6C))
                START_ACTION_UPRIGHT(FighterShot6C);
            if (window <= lookup_command_gate_value(FighterShotC) && CANCEL_BY_HIT_ALLOWED)
                START_ACTION_UPRIGHT(FighterShotC);
        } else {
            if (spirit < 200)
                return;
            if (!CANCEL_BY_HIT_ALLOWED)
                return;
            if (DOWN_HELD && window <= lookup_command_gate_value(FighterAirShot2C))
                START_ACTION_UPRIGHT(FighterAirShot2C);
            if (input_vertical == 0 && FORWARD_HELD &&
                window <= lookup_command_gate_value(FighterAirShot6C))
                START_ACTION_UPRIGHT(FighterAirShot6C);
            if (window <= lookup_command_gate_value(FighterAirShotC) && CANCEL_BY_HIT_ALLOWED)
                START_ACTION_UPRIGHT(FighterAirShotC);
        }
    }
}

namespace th105 {
#undef START_ACTION_UPRIGHT
#undef START_SKILL_UPRIGHT
}
