#include "characters/FighterCommandBits.hpp"
#include "Collision.hpp"
#include "battle/SharedBattleRuntime.hpp"
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"

namespace th105 {

int Character::select_guard_outcome(unsigned incoming_attack_flags)
{
    if ((incoming_attack_flags & PatUnguardable) != 0) {
        return GuardNone;
    }
    if (guard_disabled_time != 0) {
        return GuardNone;
    }

    const unsigned current_flags = attack_state.collision_frame->state_flags;
    if ((current_flags & PatForceGuardWithoutReaction) != 0) {
        return GuardWithoutActionChange;
    }
    if ((current_flags & PatCanGuard) == 0) {
        return GuardNone;
    }

    // Guard/recovery can continue without rechecking the retreat input.
    if (static_cast<unsigned char>(is_in_guard_or_recovery_range(this)) != 0) {
        if (input_binding == 0) {
            if (fighter_category == FighterCategoryPracticeDummy) {
                if (g_practice_settings->guard_policy == PracticeGuardStanding) {
                    input_vertical = 0;
                } else if (g_practice_settings->guard_policy == PracticeGuardCrouching) {
                    input_vertical = 1;
                } else if ((incoming_attack_flags & PatAllowsStandingGuard) == 0) {
                    input_vertical = 1;
                } else {
                    input_vertical = 0;
                }
            } else if ((incoming_attack_flags & PatAllowsStandingGuard) == 0) {
                input_vertical = 1;
            } else {
                input_vertical = 0;
            }
        }
    } else {
        if (input_binding == 0) {
            bool synthesize_guard_input = false;
            if (fighter_category == FighterCategoryPracticeDummy) {
                input_vertical = 0;
                input_horizontal = 0;
                synthesize_guard_input = g_practice_settings->dummy_guard_start_allowed > 0;
            } else {
                switch (g_battle_difficulty) {
                case DifficultyEasy:
                    if (static_cast<unsigned>(selector_random_roll(100)) < 70) {
                        synthesize_guard_input = true;
                    }
                    break;
                case DifficultyNormal:
                    if (static_cast<unsigned>(selector_random_roll(100)) < 95) {
                        synthesize_guard_input = true;
                    }
                    break;
                default:
                    synthesize_guard_input = true;
                    break;
                }
            }

            if (synthesize_guard_input) {
                if (attack_state.opponent->position_x - position_x > 0.0f) {
                    input_horizontal = -1;
                } else {
                    input_horizontal = 1;
                }
                if (fighter_category == FighterCategoryPracticeDummy) {
                    if (g_practice_settings->guard_policy == PracticeGuardStanding) {
                        input_vertical = 0;
                    } else if (g_practice_settings->guard_policy == PracticeGuardCrouching) {
                        input_vertical = 1;
                    } else if ((incoming_attack_flags & PatAllowsStandingGuard) == 0) {
                        input_vertical = 1;
                    } else {
                        input_vertical = 0;
                    }
                } else if ((incoming_attack_flags & PatAllowsStandingGuard) == 0) {
                    input_vertical = 1;
                } else {
                    input_vertical = 0;
                }
            }
        }

        // Use the opponent's current X, not sprite facing or the projectile's X.
        if (bypass_guard_direction_check == 0 &&
            ((attack_state.opponent->position_x - position_x) * input_horizontal > 0.0f ||
             input_horizontal == 0)) {
            return GuardNone;
        }
    }

    if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) == 0 ||
        (attack_state.collision_frame->state_flags & PatUseAirborneReaction) != 0) {
        return (incoming_attack_flags & PatAllowsAirGuard) != 0 ? GuardAirborne : GuardNone;
    }
    if (input_vertical > 0) {
        if ((incoming_attack_flags & PatAllowsCrouchingGuard) != 0) {
            return GuardCrouching;
        }
        if ((incoming_attack_flags & PatDisallowWrongStanceGuard) == 0) {
            return GuardCrouchingWrongStance;
        }
        return GuardNone;
    }
    if ((incoming_attack_flags & PatAllowsStandingGuard) != 0) {
        return GuardStanding;
    }
    if ((incoming_attack_flags & PatDisallowWrongStanceGuard) == 0) {
        return GuardStandingWrongStance;
    }
    return GuardNone;
}

} // namespace th105
