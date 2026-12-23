#pragma once

// Shorthands shared by the fighters' dispatch_input functions. They read the
// input, attack and command state of the Character they are expanded in.

#define ON_SURFACE (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) != 0)

// Below FighterHitCancelOnlyFirst an action may always be cancelled; above it
// only after a hit other than a reversal contact.
#define CANCEL_BY_HIT_ALLOWED                                                                     \
    ((current_action > FighterHitCancelOnlyFirst - 1 && attack_state.collision_result != 0 &&     \
         attack_state.collision_result != th105::CollisionReversalContact) ||                     \
        current_action < FighterHitCancelOnlyFirst)

#define SKILL_CANCEL_AVAILABLE(cancel_blocked)                                                    \
    (current_action >= FighterSkillActionFirst && current_action <= FighterSkillActionLast &&     \
        (cancel_blocked) == 0)

#define SKILL_ALLOWED(key, cancel_blocked)                                                        \
    (window <= lookup_command_gate_value(key) || SKILL_CANCEL_AVAILABLE(cancel_blocked))

#define DOWN_HELD (input_vertical > 0 || previous_input.vertical > 0)
#define FORWARD_HELD (input_horizontal * facing > 0 || previous_input.horizontal * facing > 0)

// Starts a skill action and returns from the input dispatch.
#define START_SKILL(key, cancel_blocked)                                                          \
    {                                                                                             \
        (cancel_blocked) = 1;                                                                     \
        reset_input_history(this);                                                                \
        if (window >= ComboCancelWindowThreshold)                                                 \
            combo_modifiers |= ComboSkillCancel;                                                  \
        set_action(key);                                                                          \
        return;                                                                                   \
    }

// Starts an ordinary action and returns from the input dispatch.
#define START_ACTION(key)                                                                         \
    {                                                                                             \
        set_action(key);                                                                          \
        reset_input_snapshot();                                                                   \
        return;                                                                                   \
    }
