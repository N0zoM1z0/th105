#pragma once
#include "characters/ScriptRandom.hpp"

// Shorthands shared by the fighters' and their objects' action scripts.

// The first tick of a sequence.
#define AT_SEQUENCE_START(sequence) \
    (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == (sequence))

#define OUTSIDE_BOUNDS(max_x, min_x, max_y, min_y) \
    (position_x > (max_x) || position_x < (min_x) || position_y > (max_y) || position_y < (min_y))

// Spawn a child object at this object's position and facing, passing `payload`.
#define SPAWN_PARENTED(action, layer, count) \
    spawn_parented_related_object(action, position_x, position_y, facing, layer, payload, count)
#define SPAWN_UNPARENTED(action, layer, count) \
    spawn_unparented_related_object(action, position_x, position_y, facing, layer, payload, count)

#define SPAWN_UNPARENTED_WITH(action, layer, words) \
    spawn_unparented_related_object(action, position_x, position_y, facing, layer, words, 3)

// Set the three payload words passed to a spawned object.
#define SET_PAYLOAD(payload, first, second, third) \
    do {                                           \
        payload[0] = first;                        \
        payload[1] = second;                       \
        payload[2] = third;                        \
    } while (0)

// Fade by `step` while the alpha lasts, then retire the object.
#define FADE_OR_RETIRE(threshold, step) \
    do {                                \
        if (color_alpha >= (threshold)) \
            color_alpha -= (step);      \
        else {                          \
            retire();                   \
            return;                     \
        }                               \
    } while (0)

// Scale uniformly by a random amount above `base`.
#define SCALE_RANDOMLY(bound, factor, base)                 \
    {                                                       \
        float const product = RANDOM_FLOAT(bound) * factor; \
        scale_y = scale_x = product + base;                 \
    }

#define DEACTIVATE_AND_RETURN() \
    {                           \
        --active;               \
        return;                 \
    }

#define STEP_POSITION_VELOCITY_FIRST()                 \
    do {                                               \
        position_x = facing * velocity_x + position_x; \
        position_y = velocity_y + position_y;          \
    } while (0)

#define AT_SEQUENCE_FRAME(n, f) (sequence_index == n && frame_timer == 0 && frame_index == f)

#define ADVANCE_TO(n)                     \
    do {                                  \
        if (advance_frame_and_dispatch()) \
            set_action(n);                \
    } while (0)

#define STEP_POSITION()                    \
    do {                                   \
        position_x += facing * velocity_x; \
        position_y += velocity_y;          \
    } while (0)

#define SET_SCALE(v) scale_y = scale_x = v

#define FADE_ABOVE_OR_RETIRE(t, d) \
    do {                           \
        if (color_alpha > t)       \
            color_alpha -= d;      \
        else {                     \
            retire();              \
            return;                \
        }                          \
    } while (0)

#define DEACTIVATE_AFTER_LAST_FRAME()     \
    {                                     \
        if (advance_frame_and_dispatch()) \
            --active;                     \
        return;                           \
    }

#define RETIRE_AND_RETURN() \
    do {                    \
        retire();           \
        return;             \
    } while (0)

#define SCALE_RANDOMLY_INLINE(n, factor, base) scale_y = scale_x = (random_float(n) * factor + base)

#define SPAWN_AT(a, x, y, l, c) spawn_unparented_related_object(a, x, y, facing, l, payload, c)
