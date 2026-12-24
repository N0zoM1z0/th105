#pragma once
#include "characters/ScriptRandom.hpp"

// Shorthands shared by the fighters' and their objects' action scripts.

// The first tick of a sequence.
#define AT_SEQUENCE_START(sequence) \
    (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == (sequence))

#define OUTSIDE_BOUNDS(max_x, min_x, max_y, min_y) \
    (position_x > (max_x) || position_x < (min_x) || position_y > (max_y) || position_y < (min_y))

// Spawn a child object at this object's position and facing, passing `params`.
#define SPAWN_PARENTED(action, layer, count) \
    spawn_parented_related_object(action, position_x, position_y, facing, layer, params, count)
#define SPAWN_UNPARENTED(action, layer, count) \
    spawn_unparented_related_object(action, position_x, position_y, facing, layer, params, count)

// The same at a given position.
#define SPAWN_PARENTED_AT(action, x, y, layer, count) \
    spawn_parented_related_object(action, x, y, facing, layer, params, count)
#define SPAWN_UNPARENTED_AT(action, x, y, layer, count) \
    spawn_unparented_related_object(action, x, y, facing, layer, params, count)

// Spawn at this object's position with the three words in `params`.
#define SPAWN_UNPARENTED_WITH(action, layer, params) \
    spawn_unparented_related_object(action, position_x, position_y, facing, layer, params, 3)

// Set the heading, speed and variant passed to a spawned object.
#define SET_SPAWN_PARAMS(params, first, second, third) \
    do {                                               \
        params[SpawnParamHeading] = first;             \
        params[SpawnParamSpeed] = second;              \
        params[SpawnParamVariant] = third;             \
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

// Retire through the active count of a fixed-size pool.
#define DEACTIVATE_AND_RETURN() \
    {                           \
        --active;               \
        return;                 \
    }

#define DEACTIVATE_AFTER_LAST_FRAME() \
    {                                 \
        if (advance_animation())      \
            --active;                 \
        return;                       \
    }

#define RETIRE_AND_RETURN() \
    do {                    \
        retire();           \
        return;             \
    } while (0)

#define RETIRE_AFTER_LAST_FRAME() \
    do {                          \
        if (advance_animation())  \
            retire();             \
        return;                   \
    } while (0)

// The first tick of a frame.
#define AT_SEQUENCE_FRAME(sequence, frame) \
    (sequence_index == sequence && frame_timer == 0 && frame_index == frame)

#define ADVANCE_TO(action)       \
    do {                         \
        if (advance_animation()) \
            set_action(action);  \
    } while (0)

#define STEP_POSITION()                    \
    do {                                   \
        position_x += facing * velocity_x; \
        position_y += velocity_y;          \
    } while (0)

#define SET_SCALE(scale) scale_y = scale_x = scale

#define FADE_ABOVE_OR_RETIRE(threshold, step) \
    do {                                      \
        if (color_alpha > threshold)          \
            color_alpha -= step;              \
        else {                                \
            retire();                         \
            return;                           \
        }                                     \
    } while (0)

#define SCALE_RANDOMLY_INLINE(bound, factor, base) \
    scale_y = scale_x = (random_float(bound) * factor + base)

// A dash line at a random spot around the fighter.
#define EMIT_DASH_LINE(direction)                                                      \
    do {                                                                               \
        emit_effect(CommonEffectDashLineAlternate,                                     \
                    position_x + 50.0 - static_cast<float>(mt19937_next_u32() % 100u), \
                    (mt19937_next_u32() % 200u) + position_y, direction, 1);           \
    } while (0)
