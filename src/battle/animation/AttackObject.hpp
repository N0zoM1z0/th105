#pragma once

#include "AnimationSpriteState.hpp"
#include "AnimationAuxiliarySprite.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "PatResourceContracts.hpp"
#include "battle/fighter/CharacterWaveHandle.hpp"

#include <stddef.h>
#include <map>
#include <vector>

namespace th105 {
class Character;

// AttackObjectState::skill_index of an attack no skill level scales, and the
// entries in Character::skill_levels.
enum { NoSkillIndex = -1, SkillLevelSlotCount = 32 };

// An extra attack box a script attaches to an object, rotated by angle
// degrees about (pivot_x, pivot_y) when angle is nonzero.
struct AttackBounds {
    LocalAabb box;
    short angle;
    short pivot_x;
    short pivot_y;
};
}

// Every target construction of the base calls its out-of-line constructor at
// 0x00421FF0, which constructs the inline animation state.
// The state below is the layout AnimationSpriteState also describes for
// views that address it from outside an object.
class AnimationObjectBase {
public:
    AnimationObjectBase();

    // 0x00435110: default centre, colour, scale and rotation.
    void reset_transform();
    // 0x00435160: velocity from an angle in degrees and a speed.
    void set_velocity_polar(float angle, float magnitude);
    // A battle random number in [lower, upper) (0x004351A0); ignores this.
    int selector_random_range(int lower, int upper);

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
    // 0 plain, 1 grayscale, 3 tint with alpha, 4 tint, 5 grayscale tint.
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

class AnimationObject : public AnimationObjectBase, public Environment {
public:
    AnimationObject()
    {
        aux_sprite = 0;
        screen_space = 0;
        stage_projection_enabled = 0;
    }
    virtual ~AnimationObject() throw()
    {
        if (aux_sprite != 0) {
            delete aux_sprite;
            aux_sprite = 0;
        }
    }
    virtual void set_action_sequence(short action, int sequence);
    virtual void set_action(short action);
    virtual void select_sequence(short sequence) = 0;
    virtual void reset_sequence() = 0;
    virtual unsigned char next_sequence_block() = 0;
    virtual void previous_sequence_block() = 0;
    virtual void set_sequence_frame(short frame) = 0;
    virtual unsigned char next_sequence_frame() = 0;
    virtual void previous_sequence_frame() = 0;
    virtual void update_action() = 0;
    virtual void render_main();
    virtual void render_stage_projection();
    virtual void prepare_render_transform();
    virtual void render_color_mode();
    void apply_current_frame();
    // 0x00435240: emit effect `effect_code` at (x, y) with this object as
    // its context. Fighters, their objects and effects all call it.
    void emit_effect(short effect_code, float x, float y, unsigned char direction, int layer);
    // 0x004359F0: play system sound `index`; the object is not used.
    void play_shared_sound(unsigned index);
    // True once the object is at or below the stage surface and falling.
    bool has_crossed_stage_surface_while_descending();
    void set_sprite_uv_size(float width, float height);
    void release_auxiliary_renderer();
    // 0x004351C0: count a frame; at the frame's end step to the next frame
    // and, when the block ends, to the next block.
    unsigned char advance_animation();

    // The owning fighter's texture handles; objects copy the pointer.
    std::vector<th105::DesignTextureHandle> *texture_handles;
    unsigned char screen_space;
    unsigned char stage_projection_enabled;
    float stage_projection_y_offset;
    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    short sequence_frame_count;
    short unused_after_frame_count;
    short frame_duration;
    // The frame on screen: a pattern record of the current block.
    th105::FrameData *render_frame;
    // Owned by replace_auxiliary_sprite (0x0045CD70): 0x108 bytes with a
    // CSpriteEx at offset 0.
    th105::AuxiliarySprite *aux_sprite;
};

// Tail of AttackObject, assigned by its constructor after the base and the
// derived vptr.
class AttackObjectState {
public:
    __forceinline AttackObjectState()
    {
        attack_box_shape_ptrs[0] = 0;
        attack_box_shape_ptrs[1] = 0;
        attack_box_shape_ptrs[2] = 0;
        attack_box_shape_ptrs[3] = 0;
        attack_box_shape_ptrs[4] = 0;
        hurt_box_shape_ptrs[0] = 0;
        hurt_box_shape_ptrs[1] = 0;
        hurt_box_shape_ptrs[2] = 0;
        hurt_box_shape_ptrs[3] = 0;
        hurt_box_shape_ptrs[4] = 0;
        attack_box_count = 0;
        hurt_box_count = 0;
        collision_box_ptr = 0;
        prepared_frame = 0;
        bounds = 0;
        collision_result = 0;
        remaining_hits = 0;
        hit_stop = 0;
        reflection_count = 0;
        reflection_disabled = 0;
        round_damage = 0;
        owner_fighter = 0;
        credited_fighter = 0;
        opponent = 0;
        skill_index = th105::NoSkillIndex;
    }

    // The pattern record collision tests use (usually the frame on screen).
    th105::CharacterFrameData *collision_frame;
    // The current block of the current action's sequence chain.
    th105::PatGroup *sequence_block;
    // The fighter's actions: action number to the first block of its chain.
    std::map<int, th105::PatGroup *> *action_tree;
    th105::WaveHandle *wave_handles;
    // Borrowed from the spawning manager (or self for a fighter).
    // Reflection leaves this fighter and its move data in place.
    th105::Character *owner_fighter;
    // Reflection can change combo, card and healing credit independently
    // of the manager that owns this object.
    th105::Character *credited_fighter;
    th105::Character *opponent;
    short health;
    short max_health;
    int round_damage;
    // The entry of the owner's skill_levels that scales the damage.
    signed char skill_index;
    unsigned collision_result;
    signed char remaining_hits;
    short hit_stop;
    // A reflection increments this on both the reflector and its target.
    unsigned char reflection_count;
    unsigned char reflection_disabled;
    float hit_velocity_x;
    float hit_velocity_y;
    th105::AttackBounds *bounds;
    // Saved at collision preparation, before clashes or hits mutate the live state.
    // Damage scaling reads prepared_health; collision filters and responses
    // read the saved frame, sequence, and remaining-hit byte.
    short prepared_health;
    unsigned prepared_collision_result;
    unsigned char prepared_remaining_hits;
    unsigned short unread_prepared_word; // Cleared during preparation; no confirmed reader.
    // Also keys the cache of box counts and shape pointers.
    th105::CharacterFrameData *prepared_frame;
    th105::PatGroup *prepared_sequence;
    short prepared_action;
    signed char prepared_facing;
    signed char attack_box_count;
    signed char hurt_box_count;
    // The current frame's boxes in world coordinates; a box rotated by the
    // frame carries its two edge vectors as a shape.
    th105::LocalAabb hurt_boxes[5];
    th105::LocalAabb attack_boxes[5];
    th105::RotatedBoxEdges attack_box_shapes[5];
    th105::RotatedBoxEdges hurt_box_shapes[5];
    th105::LocalAabb collision_box;
    th105::RotatedBoxEdges *attack_box_shape_ptrs[5];
    th105::RotatedBoxEdges *hurt_box_shape_ptrs[5];
    th105::LocalAabb *collision_box_ptr;
};

class AttackObject : public AnimationObject {
public:
    AttackObject();
    virtual ~AttackObject() throw();
    virtual void set_action_sequence(short action, int sequence);
    virtual void set_action(short action);
    virtual void select_sequence(short sequence);
    virtual void reset_sequence();
    virtual unsigned char next_sequence_block();
    virtual void previous_sequence_block();
    virtual void set_sequence_frame(short frame);
    virtual unsigned char next_sequence_frame();
    virtual void previous_sequence_frame();
    virtual void finalize_action() = 0;

    // Plays the object's sound effect `index` (at most 0x3F).
    void play_character_sound(unsigned index);
    // Set the battle background layout's runtime scalar (0x004359D0).
    void shake_camera(float value);
    void set_attack_bounds(int x1, int y1, int x2, int y2, short angle, short pivot_x,
                           short pivot_y);
    // 0x0045E950: outline the object's boxes.
    void render_debug_geometry();
    // The damage scale of a hit from this object: the owner's attack
    // multiplier, the opponent's damage-taken multiplier, the combo rate,
    // the opponent's health, the skill level and the combo modifiers.
    // Scripted damage uses live health and frame flags; collision uses the
    // prepared snapshot of both.
    float calculate_live_damage_scale();
    float calculate_prepared_damage_scale();
    int calculate_scaled_hit_damage();
    int calculate_scaled_chip_damage();
    void replace_auxiliary_sprite(short resource_id);
    // 0x0045C060: pass a hit quantity on to the opponent pair.
    void deal_direct_damage(int base_damage, int combo_rate_per_thousand, short combo_hit_delta,
                            signed char use_live_damage_scale);

    AttackObjectState attack_state;
    // Show frame frame_index of the current block.
    void apply_sequence_frame();
};

typedef char AnimationObjectBase_size_must_be_0x12c[sizeof(AnimationObjectBase) == 0x12c ? 1 : -1];
typedef char Environment_empty_base_size[sizeof(Environment) == 1 ? 1 : -1];
typedef char AnimationObject_owned_state_offset[offsetof(AnimationObject, texture_handles) == 0x130
                                                    ? 1
                                                    : -1];
typedef char AnimationObject_position_offset_must_be_0xec
    [offsetof(AnimationObject, position_x) == 0xec ? 1 : -1];
typedef char AnimationObject_environment_flag_offset_must_be_0x134
    [offsetof(AnimationObject, screen_space) == 0x134 ? 1 : -1];
typedef char AnimationObject_stage_projection_layout
    [offsetof(AnimationObject, stage_projection_enabled) == 0x135 &&
             offsetof(AnimationObject, stage_projection_y_offset) == 0x138
         ? 1
         : -1];
typedef char
    AnimationObject_action_offset[offsetof(AnimationObject, current_action) == 0x13c ? 1 : -1];
typedef char
    AnimationObject_frame_offset[offsetof(AnimationObject, render_frame) == 0x150 ? 1 : -1];
typedef char AnimationObject_pointer_offset_must_be_0x154
    [offsetof(AnimationObject, aux_sprite) == 0x154 ? 1 : -1];
typedef char AnimationObject_size_must_be_0x158[sizeof(AnimationObject) == 0x158 ? 1 : -1];
typedef char AttackObjectState_size_must_be_0x1d8[sizeof(AttackObjectState) == 0x1d8 ? 1 : -1];
typedef char AttackObjectState_fighter_link_offsets
    [offsetof(AttackObjectState, action_tree) == 0x08 &&
             offsetof(AttackObjectState, owner_fighter) == 0x10 &&
             offsetof(AttackObjectState, credited_fighter) == 0x14 &&
             offsetof(AttackObjectState, opponent) == 0x18
         ? 1
         : -1];
typedef char
    AttackObjectState_reflection_layout[offsetof(AttackObjectState, reflection_count) == 0x30 &&
                                                offsetof(AttackObjectState, reflection_disabled) ==
                                                    0x31
                                            ? 1
                                            : -1];
typedef char
    AttackObject_state_offset_must_be_0x158[offsetof(AttackObject, attack_state) == 0x158 ? 1 : -1];
typedef char AttackObject_size_must_be_0x330[sizeof(AttackObject) == 0x330 ? 1 : -1];
