#pragma once
#include "characters/ScriptRandom.hpp"

// Shorthands shared by the fighters' and their objects' action scripts.

// The first tick of a sequence.
#define AT_SEQUENCE_START(sequence)                                                               \
    (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == (sequence))

#define OUTSIDE_BOUNDS(max_x, min_x, max_y, min_y)                                                \
    (position_x > (max_x) || position_x < (min_x) || position_y > (max_y) || position_y < (min_y))

// Spawn a child object at this object's position and facing, passing `payload`.
#define SPAWN_PARENTED(action, layer, count)                                                      \
    spawn_parented_related_object(action, position_x, position_y, facing, layer, payload, count)
#define SPAWN_UNPARENTED(action, layer, count)                                                    \
    spawn_unparented_related_object(action, position_x, position_y, facing, layer, payload, count)

#define SPAWN_UNPARENTED_WITH(action, layer, words)                                                \
    spawn_unparented_related_object(action, position_x, position_y, facing, layer, words, 3)

// Set the three payload words passed to a spawned object.
#define SET_PAYLOAD(payload, first, second, third)                                                \
    do {                                                                                          \
        payload[0] = first;                                                                       \
        payload[1] = second;                                                                      \
        payload[2] = third;                                                                       \
    } while (0)

// Fade by `step` while the alpha lasts, then retire the object.
#define FADE_OR_RETIRE(threshold, step)                                                           \
    do {                                                                                          \
        if (color_alpha >= (threshold))                                                           \
            color_alpha -= (step);                                                                \
        else {                                                                                    \
            retire();                                                                             \
            return;                                                                               \
        }                                                                                         \
    } while (0)

// Scale uniformly by a random amount above `base`.
#define SCALE_RANDOMLY(bound, factor, base)                                                       \
    {                                                                                             \
        float const product = RANDOM_FLOAT(bound) * factor;                                       \
        scale_y = scale_x = product + base;                                                       \
    }
