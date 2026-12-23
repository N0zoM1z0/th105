#pragma once
#include "characters/ScriptRandom.hpp"

// Shorthands shared by the computer player's policies and the story control
// modes. They read the state of the Character they are expanded in.

// The fighter is free to act.
#define IDLE_OR_STANDING (current_action == FighterStoryIdle || current_action == FighterStand)

// A combo roll of 0..99, taken once when an attack connects.
#define ROLL_COMBO()                                                                              \
    if (attack_state.collision_result == 0)                                                       \
        cpu_combo_roll = 0;                                                                       \
    else if (attack_state.collision_result != th105::CollisionReversalContact &&                  \
             cpu_combo_roll == 0)                                                                 \
    cpu_combo_roll = selector_random_roll(100)
#define COMBO_ROLL_IN(first, last) (cpu_combo_roll >= (first) && cpu_combo_roll <= (last))
#define PHASE_IN(first, last) (control_phase >= (first) && control_phase <= (last))

// Press a button with a direction and leave the enclosing switch.
#define PRESS_AND_BREAK(button, horizontal, vertical)                                             \
    {                                                                                             \
        (button) = 2;                                                                             \
        input_horizontal = (horizontal);                                                          \
        input_vertical = (vertical);                                                              \
        break;                                                                                    \
    }

#ifndef INPUT_DONE
#define INPUT_DONE                                                                                \
    {                                                                                             \
        input_bc = 2;                                                                             \
        break;                                                                                    \
    }
#endif

// Use the spell card at the front of the hand with a chance out of 1000.
#define TRY_SPELL(condition, chance, card)                                                        \
    if ((condition) && RANDOM_BELOW(1000) < (chance) && hand[0].record_id == (card))              \
    INPUT_DONE

#define CHOOSE_PLAN(plan)                                                                         \
    {                                                                                             \
        cpu_input_plan = plan;                                                                    \
        return;                                                                                   \
    }
#define CHOOSE_PLAN_FOR(plan, bound, minimum)                                                     \
    {                                                                                             \
        cpu_input_plan = plan;                                                                    \
        control_delay = selector_random_roll(bound) + (minimum);                                  \
        return;                                                                                   \
    }
#define WAIT_FOR(bound)                                                                           \
    {                                                                                             \
        control_delay = selector_random_roll(bound);                                              \
        return;                                                                                   \
    }

#define BACK_TO_WALL                                                                              \
    ((facing == 1 && position_x < 240.0) || (facing == -1 && position_x > 1040.0f))
#define AWAY_FROM_WALL                                                                            \
    ((facing == 1 && position_x >= 240.0) || (facing == -1 && position_x <= 1040.0f))

// The opponent is at least this many degrees above the fighter's facing.
#define OPPONENT_ELEVATION_AT_LEAST(degrees)                                                      \
    (-(int)(short)(int)atan2_degrees(attack_state.opponent->position_y - position_y,              \
          (float)facing * (attack_state.opponent->position_x - position_x)) >=                    \
        (degrees))
