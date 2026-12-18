#pragma once

// JP1.06a496540 runtime owner view. Lifecycle and original nominal identities
// remain unqualified; the unused380 slot deliberately retains unknown type.
#include "characters/CharacterObject.hpp"
#include <deque>
#include <stddef.h>

class Reimu;

namespace th105 { namespace reimu_object_model {

struct MotionFields {
    float velocity_x, velocity_y;
    unsigned char unknown_08[4];
    float acceleration_y;
};

// Observed sprite storage with motion fields already used by the real owner.
// These model names do not assert original C++ nominal identities.
class EffectSpriteView : public ::CSpriteEx {
public:
    float position_x, position_y;
    union {
        unsigned char unknown_0f0[0x10];
        MotionFields motion_0f0;
    };
    signed char facing;
    unsigned char unknown_101[3];
    float center_x, center_y;
    unsigned color;
    int color_mode;
    unsigned char unknown_114[4];
    float scale_x, scale_y;
    float rotation_x, rotation_y, rotation_z;
};

class AnimationObjectBaseView {
public:
    EffectSpriteView sprite_state;
};

class AnimationObjectView : public AnimationObjectBaseView, public ::Environment {
public:
    virtual ~AnimationObjectView() throw();
    virtual void set_action_sequence(short action, int sequence);
    virtual void set_action(short action);
    // Word-facing view supported by 4A1CE0 and the 45C390 consumer witness.
    virtual void select_sequence(short sequence) = 0;
    virtual void reset_sequence() = 0;
    virtual unsigned char next_sequence_block() = 0;
    virtual void previous_sequence_block() = 0;
    virtual void set_sequence_frame(short frame) = 0;
    virtual unsigned char next_sequence_frame() = 0;
    virtual void previous_sequence_frame() = 0;
    virtual void dispatch_action_state() = 0;
    virtual void render_main();
    virtual void render_to_battle_scene();
    virtual void prepare_render_transform();
    virtual void render_color_mode();
    unsigned owner_field_000;
    unsigned char flag_004;
    unsigned char flag_005;
    unsigned char unknown_006[0x1e];
    void *pointer_154;
};

class AttackObjectView : public AnimationObjectView {
public:
    virtual ~AttackObjectView() throw();
    virtual void set_action_sequence(short action, int sequence);
    virtual void set_action(short action);
    virtual void select_sequence(short sequence);
    virtual void reset_sequence();
    virtual unsigned char next_sequence_block();
    virtual void previous_sequence_block();
    virtual void set_sequence_frame(short frame);
    virtual unsigned char next_sequence_frame();
    virtual void previous_sequence_frame();
    virtual void initialize_action_entry() = 0;
    virtual void object_idle();
    ::AttackObjectState attack_state;
};

class CharacterObjectView : public ::CObjectBase, public AttackObjectView {
public:
    virtual ~CharacterObjectView();
    unsigned field_338;
    unsigned char draw_layer;
    unsigned char unknown_33d[3];
    unsigned *spawn_params;
    short field_344, field_346;
};

template <typename FighterType, typename ObjectType>
class CharacterObjectExView : public CharacterObjectView {
public:
    virtual ~CharacterObjectExView();
    void *owner_character;
    ObjectType *parent_object;
    std::deque<ObjectType *> child_objects;
    short work_short_0, work_short_1, work_short_2, work_short_3, work_short_4;
    float work_float_0, work_float_1, work_float_2, work_float_3;
    unsigned char unknown_380[4];
    short graze_count, work_short_5;
};

class ReimuObject : public CharacterObjectExView< ::Reimu, ReimuObject> {
public:
    virtual void dispatch_action_state();
    virtual void initialize_action_entry();
    void publish_battle_layout_scalar(float value);
    int has_crossed_stage_surface_while_descending();
};

typedef char MotionSize[sizeof(MotionFields)==0x10?1:-1];
typedef char SpriteSize[sizeof(EffectSpriteView)==0x12c?1:-1];
typedef char SpriteMotion[offsetof(EffectSpriteView,motion_0f0)==0xf0?1:-1];
typedef char AnimationSize[sizeof(AnimationObjectView)==0x158?1:-1];
typedef char SpriteOffset[offsetof(AnimationObjectView,sprite_state)==4?1:-1];
typedef char AttackSize[sizeof(AttackObjectView)==0x330?1:-1];
typedef char CommonSize[sizeof(CharacterObjectView)==0x348?1:-1];
typedef char OwnerSize[sizeof(ReimuObject)==0x388?1:-1];
typedef char OwnerParameters[offsetof(ReimuObject,spawn_params)==0x340?1:-1];
typedef char OwnerParent[offsetof(ReimuObject,parent_object)==0x34c?1:-1];
typedef char OwnerChildren[offsetof(ReimuObject,child_objects)==0x350?1:-1];
typedef char AbsoluteX[offsetof(ReimuObject,sprite_state)+offsetof(EffectSpriteView,position_x)==0xec?1:-1];
typedef char AbsoluteY[offsetof(ReimuObject,sprite_state)+offsetof(EffectSpriteView,position_y)==0xf0?1:-1];
typedef char AbsoluteVelocityX[offsetof(ReimuObject,sprite_state)+offsetof(EffectSpriteView,motion_0f0)+offsetof(MotionFields,velocity_x)==0xf4?1:-1];
typedef char AbsoluteVelocityY[offsetof(ReimuObject,sprite_state)+offsetof(EffectSpriteView,motion_0f0)+offsetof(MotionFields,velocity_y)==0xf8?1:-1];
typedef char AbsoluteAccelerationY[offsetof(ReimuObject,sprite_state)+offsetof(EffectSpriteView,motion_0f0)+offsetof(MotionFields,acceleration_y)==0x100?1:-1];
typedef char AbsoluteFacing[offsetof(ReimuObject,sprite_state)+offsetof(EffectSpriteView,facing)==0x104?1:-1];
typedef char OwnerState[offsetof(ReimuObject,work_short_0)==0x364?1:-1];
typedef char OwnerFloat[offsetof(ReimuObject,work_float_0)==0x370?1:-1];
typedef char OwnerUnknown[offsetof(ReimuObject,unknown_380)==0x380?1:-1];
typedef char OwnerCounter[offsetof(ReimuObject,graze_count)==0x384?1:-1];

} } // namespace th105::reimu_object_model
