#pragma once

#include <stddef.h>
#include <vector>

namespace th105 {

// Negative keys in the fighter and effect PAT action streams.
enum PatActionEntryKey { PAT_APPEND_SEQUENCE_BLOCK = -2, PAT_ACTION_ALIAS = -1 };

enum PatFrameRenderStyle {
    PAT_FRAME_DOUBLE_SCALE = 0,
    PAT_FRAME_UNSCALED = 1,
    PAT_FRAME_CUSTOM_RENDER = 2
};

// Selectors in the file; the render backend uses a different numbering.
enum PatBlendSelector {
    PAT_BLEND_ALPHA = 0,
    PAT_BLEND_ADDITIVE = 1,
    PAT_BLEND_REVERSE_SUBTRACT = 2
};

struct PatFrameRenderOptions {
    unsigned blend_mode;
    union {
        unsigned tint_argb;
        struct {
            unsigned char tint_blue;
            unsigned char tint_green;
            unsigned char tint_red;
            unsigned char tint_alpha;
        };
    };
    // One file scale supplies all three stored axes.
    float scale_x, scale_y, scale_z;
    float rotation_x, rotation_y, rotation_z;
};

// A frame's collision box in frame coordinates: the body box, the hit and
// hurt boxes, and the oriented-box descriptors all use this 16-byte shape.
struct LocalAabb {
    int left;
    int top;
    int right;
    int bottom;
};

typedef char LocalAabb_size[sizeof(LocalAabb) == 0x10 ? 1 : -1];

// A rotated box's two edge vectors (x0, y0) and (x1, y1).
struct ShapeWords {
    int x0;
    int y0;
    int x1;
    int y1;
};

class FrameData {
public:
    FrameData();
    virtual ~FrameData();

    // Raw 16-bit frame fields; render/animation views interpret these bits.
    unsigned short pivot_x_bits, pivot_y_bits;
    unsigned short duration_bits, texture_index_bits;
    unsigned short texture_x_bits, texture_y_bits;
    unsigned short texture_width_bits, texture_height_bits;
    unsigned char render_style;
    // +15..+17 are natural alignment padding, not assignment members.
    PatFrameRenderOptions *render_options;
};

typedef char FrameData_base_size[sizeof(FrameData) == 0x1c ? 1 : -1];
typedef char FrameData_first_word_offset[offsetof(FrameData, pivot_x_bits) == 4 ? 1 : -1];
typedef char FrameData_last_word_offset[offsetof(FrameData, texture_height_bits) == 0x12 ? 1 : -1];
typedef char FrameData_render_style_offset[offsetof(FrameData, render_style) == 0x14 ? 1 : -1];
typedef char FrameData_payload_offset[offsetof(FrameData, render_options) == 0x18 ? 1 : -1];

// Geometry controls in CharacterFrameData::state_flags. A supplied attack descriptor
// takes precedence over rotation from the object's angle and pivot.
enum PatFrameGeometryFlags {
    PatRotateLocalAttackBoxes = 0x00400000,
    PatRotateLocalHurtBoxes = 0x00800000,
    PatCopyAttackBoxesToHurtBoxes = 0x01000000,
};

// State of the frame's actor, interpreted by the relevant collision pass.
// Bit 0x40 makes a fighter eligible for a counter hit; on an object it
// selects attack-box damage instead of an ordinary projectile clash.
enum PatFrameStateFlags {
    // Select the standing or crouching grounded hit reaction.
    PatStandingFrame = 0x00000001,
    PatCrouchingFrame = 0x00000002,
    PatUseAirborneReaction = 0x00000004,
    PatCanGuard = 0x00000010,
    PatAllowFighterAttackInput = 0x00000020,
    PatCounterHitWindow = 0x00000040,
    PatObjectDamageTarget = 0x00000040,
    PatSuppressHitReactionGain = 0x00000080,
    PatHalveHitReactionGain = 0x00000100,
    PatForceGuardWithoutReaction = 0x00000200,
    PatGrazing = 0x00000400,
    PatRefreshThrowImmunity = 0x00001000,
    PatThrowImmuneMask = 0x00000800 | PatRefreshThrowImmunity,
    PatMeleeImmune = 0x00002000,
    PatProjectileImmune = 0x00004000,
    // At least one of these must pair with the incoming attack's contact tag.
    PatReversalWindowA = 0x00008000,
    PatReversalWindowB = 0x00010000,
    PatReversalWindowC = 0x00020000,
    PatReversalWindowProjectile = 0x00040000,
    PatObjectReflector = 0x00080000,
    PatSuppressAirRecovery = 0x00100000,
    PatFighterMovementInputOverride = 0x00200000,
};

enum PatAttackFlags {
    PatAlternateStandingReaction = 0x00000001,
    PatAllowsStandingGuard = 0x00000002,
    PatAllowsCrouchingGuard = 0x00000004,
    PatAllowsAirGuard = 0x00000008,
    PatUnguardable = 0x00000010,
    PatBypassFrameReactionResistance = 0x00000020,
    PatDisallowWrongStanceGuard = 0x00000040,
    PatThrowUsesBodyBox = 0x00000080,
    PatCounterHitEligible = 0x00000400,
    PatUseHailDamageScale = 0x00000800,
    PatUseDrizzleDamageScale = 0x00001000,
    PatReversalContactA = 0x00002000,
    PatReversalContactB = 0x00004000,
    PatReversalContactC = 0x00008000,
    PatReversalContactProjectile = 0x00010000,
    PatUnreflectable = 0x00020000,
    PatBypassProjectileImmunity = 0x00040000,
    PatCrushWrongStanceGuard = 0x00080000,
    PatCanHitOwnSide = 0x00100000,
    PatProjectileBit = 22,
    PatProjectile = 1 << PatProjectileBit,
    PatUngrazeable = 0x00800000,
    PatGrazeCostsSpirit = 0x01000000,
};

class CharacterFrameData : public FrameData {
public:
    CharacterFrameData();
    virtual ~CharacterFrameData();

    // Hit resolution reads these signed words through the prepared frame.
    // Object damage also uses base_hit_damage, without fighter scaling.
    short base_hit_damage;
    short combo_rate_per_thousand;
    short base_chip_damage;
    short guard_spirit_damage;
    short target_untech_frames;
    short hit_reaction_gain;
    short hit_limit_gain;
    unsigned short source_hitstop;
    unsigned short target_hitstop;
    unsigned short source_guard_hitstop;
    unsigned short target_guard_hitstop;
    short hit_card_gain;
    unsigned short guard_card_gain;
    unsigned short airborne_hit_action; // Also read for terminal hit reactions.
    unsigned short ground_hit_action_override;
    // +0x3A..+0x3B are natural alignment padding and are not copy members.
    float target_hit_velocity_x;
    float target_hit_velocity_y;
    short indexed_event;
    unsigned short effect;
    signed char reaction_action_offset; // Added to the fallback hit or ground-guard action base.
    unsigned char
        owner_combo_modifier_bits; // ORed into the attacker's combo mask after hit scaling.
    // +0x4A..+0x4B are natural alignment padding and are not copy members.
    unsigned state_flags;
    unsigned attack_flags;
    // Collision preparation interprets these raw records as boxes/descriptors.
    LocalAabb *primary_collision_box;
    std::vector<LocalAabb> local_hurt_boxes;
    std::vector<LocalAabb> local_attack_boxes;
    std::vector<ShapeWords *> attack_box_descriptors;
};

struct PatGroup {
    std::vector<CharacterFrameData> records;
    // Command records use this as a window limit; object clashes also
    // compare it when one or both operands have no clash rank.
    short command_gate_or_clash_value;
    // Fighter dispatch compares this active-block window to a destination limit.
    // Object clashes use the same word as the rank of the prepared sequence.
    short input_window_or_clash_rank;
    // Nonzero suppresses the frame-wrap signal used for automatic block advance.
    // Frames still wrap, and explicit block selection remains possible.
    unsigned char suppress_wrap_signal;
    // 0x15..0x17 are natural alignment padding; current copy construction does not copy them.
    PatGroup *previous_block; // Null on the root.
    PatGroup *next_block;     // The last block can link back to the root.

    PatGroup();
    ~PatGroup();
};

struct PatTransientPairNode {
    PatTransientPairNode *next;
    PatTransientPairNode *previous;
    void *payload;
};

int CharacterFrameData_finalize_owned_fields(CharacterFrameData *self, int selector);
int CharacterFrameData_resize_raw16_values(void *self, int count, void *source);
int __cdecl PatGroup_copy_construct(void *destination, void const *source);
int PatGroup_resize_records(PatGroup *self, int count, void *source);

typedef char PatGroup_size_must_be_0x20[sizeof(PatGroup) == 0x20 ? 1 : -1];
typedef char
    PatGroupCommandAndClashOffsets[offsetof(PatGroup, command_gate_or_clash_value) == 0x10 &&
                                           offsetof(PatGroup, input_window_or_clash_rank) == 0x12
                                       ? 1
                                       : -1];
typedef char PatGroup_links_must_begin_at_0x18[offsetof(PatGroup, previous_block) == 0x18 ? 1 : -1];
typedef char
    PatFrameRenderOptionsLayout[sizeof(PatFrameRenderOptions) == 0x20 &&
                                        offsetof(PatFrameRenderOptions, tint_argb) == 0x04 &&
                                        offsetof(PatFrameRenderOptions, tint_alpha) == 0x07 &&
                                        offsetof(PatFrameRenderOptions, scale_x) == 0x08 &&
                                        offsetof(PatFrameRenderOptions, rotation_x) == 0x14
                                    ? 1
                                    : -1];
typedef char FrameData_size_must_be_0x1c[sizeof(FrameData) == 0x1C ? 1 : -1];
typedef char CharacterFrameData_size_must_be_0x88[sizeof(CharacterFrameData) == 0x88 ? 1 : -1];
typedef char CharacterFrameData_render_style_must_be_at_0x14
    [offsetof(CharacterFrameData, render_style) == 0x14 ? 1 : -1];
typedef char CharacterFrameData_damage_and_card_offsets
    [offsetof(CharacterFrameData, base_hit_damage) == 0x1c &&
             offsetof(CharacterFrameData, combo_rate_per_thousand) == 0x1e &&
             offsetof(CharacterFrameData, base_chip_damage) == 0x20 &&
             offsetof(CharacterFrameData, hit_card_gain) == 0x32 &&
             offsetof(CharacterFrameData, guard_card_gain) == 0x34
         ? 1
         : -1];
typedef char
    CharacterFrameData_hitstop_word_offsets[offsetof(CharacterFrameData, source_hitstop) == 0x2a &&
                                                    offsetof(CharacterFrameData, target_hitstop) ==
                                                        0x2c
                                                ? 1
                                                : -1];
typedef char CharacterFrameData_state_flags_offset[offsetof(CharacterFrameData, state_flags) == 0x4c
                                                       ? 1
                                                       : -1];
typedef char CharacterFrameData_nested_vectors_must_begin_at_0x58
    [offsetof(CharacterFrameData, local_hurt_boxes) == 0x58 ? 1 : -1];
typedef char PatTransientPairNode_size_must_be_0x0c[sizeof(PatTransientPairNode) == 0x0c ? 1 : -1];

} // namespace th105
