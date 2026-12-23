#pragma once
#include "engine/Sprite.hpp"

// How render_color_mode draws the sprite.
enum AnimationColorMode {
    ColorModeNormal = 0,
    ColorModeGrayscale = 1,
    ColorModeTintWithAlpha = 3,
    ColorModeTint = 4,
    ColorModeGrayscaleTintWithAlpha = 5,
};

// Nonpolymorphic0x12C animation state owner. Its0xE8 sprite member has its own
// CEffectSprite vptr; the following state is not part of that RTTI class.
// The nominal original owner name remains unknown. It has no constructor of
// its own; AnimationObjectBase resets the state after the sprite member has
// completed construction.
struct AnimationSpriteState {
    CEffectSprite sprite;
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    float acceleration_x;
    float acceleration_y;
    signed char facing;
    // Offset of the scale and rotation center from the frame pivot.
    float center_x;
    float center_y;
    union {
        unsigned int color;
        struct {
            unsigned char color_blue;
            unsigned char color_green;
            unsigned char color_red;
            unsigned char color_alpha;
        };
    };
    // An AnimationColorMode.
    int color_mode;
    union {
        unsigned int tint;
        struct {
            unsigned char tint_blue;
            unsigned char tint_green;
            unsigned char tint_red;
            unsigned char tint_alpha;
        };
    };
    float scale_x;
    float scale_y;
    float rotation_x;
    float rotation_y;
    float rotation_z;
};
typedef char AnimationSpriteState_size[sizeof(AnimationSpriteState) == 0x12c ? 1 : -1];
typedef char AnimationSpriteState_position_offset[offsetof(AnimationSpriteState, position_x) == 0xe8
                                                      ? 1
                                                      : -1];
typedef char
    AnimationSpriteState_facing_offset[offsetof(AnimationSpriteState, facing) == 0x100 ? 1 : -1];
typedef char
    AnimationSpriteState_scale_offset[offsetof(AnimationSpriteState, scale_x) == 0x118 ? 1 : -1];
typedef char
    AnimationSpriteState_color_a_offset[offsetof(AnimationSpriteState, color_alpha) == 0x10f ? 1
                                                                                             : -1];
