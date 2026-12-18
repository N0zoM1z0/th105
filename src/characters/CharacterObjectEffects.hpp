#pragma once

#include "battle/Collision.hpp"
#include "battle/SecondaryAnimationRender.hpp"
#include "characters/AnimationSequenceVirtuals.hpp"

#include <stddef.h>

namespace th105 {

// Shared observed prefix used by all roster-owned CharacterObject families.
// Concrete character objects continue beyond +0x377.
struct CharacterObjectEffectEmitter {
    unsigned char unknown_000[0xec];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char unknown_0fc[0x08];
    signed char facing;
    unsigned char unknown_105[0x0e];
    unsigned char ping_pong_phase_113;
    unsigned char unknown_114[0x08];
    float scale_x;
    float scale_y;
    unsigned char unknown_124[0x08];
    float rotation_z;
    unsigned char unknown_130[0x0e];
    short update_mode_13e;
    unsigned char unknown_140[0x04];
    int sequence_time;
    unsigned char unknown_148[0x18];
    AnimationSequenceMap *sequence_tree_160;
    unsigned char unknown_164[0x08];
    void *related_object;
    CharacterObjectEffectEmitter *opponent;
    unsigned char unknown_174[0x1bc];
    int lifetime_330;
    unsigned char unknown_334[0x04];
    SecondaryAnimationRenderRuntimeView *secondary_renderer_338;
    unsigned char draw_layer;
    unsigned char unknown_33d[0x03];
    float *spawn_params;
    unsigned char unknown_344[0x04];
    Fighter *owner_character;
    unsigned char unknown_34c[0x18];
    unsigned short ping_pong_direction_364;
    unsigned char unknown_366[0x0a];
    float spawn_phase_370;
    float spawn_rate_374;

    void *spawn_unparented_related_object(
        int action_id,
        float x,
        float y,
        int facing,
        int draw_layer,
        const unsigned *copied_words,
        int copied_word_count);
    void *spawn_parented_related_object(
        int action_id,
        float x,
        float y,
        int facing,
        int draw_layer,
        const unsigned *copied_words,
        int copied_word_count);
    Fighter *position_relative_to_owner_offsets(int x_offset, int y_offset);
    void release_secondary_animation_renderer();
    void set_secondary_animation_alpha(unsigned char alpha);
    void set_secondary_animation_runtime_flags(
        unsigned char render_enabled, unsigned char update_step);
    void replace_secondary_animation(int key, float half_width, int subdivision_count, int band_count, int blend_mode);
    void turn_heading_toward_related(
        float heading_bias,
        float max_step,
        float y_offset);
    void update_ping_pong_motion_and_periodic_spawn();
    void emit_fighter_effect_433cc0(
        int effect_code,
        float x,
        float y,
        int direction,
        int trailing_value);
    unsigned char emit_repeated_effects_for_owner_state(
        int mode,
        int effect_200_count,
        int effect_201_count);
};

typedef char CheckCharacterObjectEffectSequenceTreeOffset[
    offsetof(CharacterObjectEffectEmitter, sequence_tree_160) == 0x160 ? 1 : -1];
typedef char CheckCharacterObjectEffectSecondaryRendererOffset[
    offsetof(CharacterObjectEffectEmitter, secondary_renderer_338) == 0x338 ? 1 : -1];
typedef char CheckCharacterObjectEffectOwnerOffset[
    offsetof(CharacterObjectEffectEmitter, owner_character) == 0x348 ? 1 : -1];
typedef char CheckCharacterObjectEffectRelatedOffset[
    offsetof(CharacterObjectEffectEmitter, related_object) == 0x16c ? 1 : -1];
typedef char CheckCharacterObjectEffectTargetOffset[
    offsetof(CharacterObjectEffectEmitter, opponent) == 0x170 ? 1 : -1];
typedef char CheckCharacterObjectEffectHeadingOffset[
    offsetof(CharacterObjectEffectEmitter, spawn_params) == 0x340 ? 1 : -1];
typedef char CheckCharacterObjectEffectModeOffset[
    offsetof(CharacterObjectEffectEmitter, update_mode_13e) == 0x13e ? 1 : -1];
typedef char CheckCharacterObjectEffectLifetimeOffset[
    offsetof(CharacterObjectEffectEmitter, lifetime_330) == 0x330 ? 1 : -1];
typedef char CheckCharacterObjectEffectDirectionOffset[
    offsetof(CharacterObjectEffectEmitter, ping_pong_direction_364) == 0x364 ? 1 : -1];
typedef char CheckCharacterObjectEffectSpawnPhaseOffset[
    offsetof(CharacterObjectEffectEmitter, spawn_phase_370) == 0x370 ? 1 : -1];
typedef char CheckCharacterObjectEffectEmitterSize[
    sizeof(CharacterObjectEffectEmitter) == 0x378 ? 1 : -1];

} // namespace th105
