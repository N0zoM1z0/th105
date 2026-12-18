#include "characters/RosterObjectPools.hpp"
#include "characters/CharacterObject.hpp"
// Original Japanese 1.06a ReimuObject vslot+3C, 0x004A1CE0 (canonical exact).
#include "battle/animation/AnimationSpriteState.hpp"
#include "engine/AngleAtan2.hpp"
#include "characters/AnimationSequenceVirtuals.hpp"
#include "characters/CharacterObjectEffects.hpp"
#include "characters/CharacterObjectRuntime.hpp"

#include <stddef.h>

namespace th105 {

int __cdecl selector_random_roll(int limit);
unsigned int __cdecl mt19937_next_u32();
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);
float __cdecl lookup_orientation_sine_quantized_abs(float phase);

class ReimuObjectActionEntryView {
public:
    virtual void scalar_delete_slot_00();
    virtual int set_action_sequence_and_finalize(short action, int sequence);
    virtual int set_action_and_finalize(short action);
    // Slot +0x0C consumes the low word in a four-byte stack slot.
    // See docs/AYA_ENTRY_SEQUENCE_WORD_ABI_2026_10_19.md for the 202-byte witness.
    virtual int select_sequence(short sequence);
    virtual int reset_sequence();
    virtual unsigned char next_sequence_block();
    virtual int previous_sequence_block();
    virtual int set_sequence_frame(short frame);
    virtual unsigned char next_sequence_frame();
    virtual int previous_sequence_frame();
    virtual void update_slot_28();
    virtual void render_main();
    virtual void render_to_battle_scene();
    virtual void prepare_render_transform();
    virtual void render_color_mode();
    virtual void initialize_action_entry();

    void continue_action_980_596370();

    AnimationSpriteState sprite_state;
    unsigned int state_130;
    unsigned char screen_space;
    unsigned char render_to_battle;
    unsigned char unknown_136[2];
    float battle_y_offset;
    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    short sequence_frame_count;
    unsigned char unknown_14a[2];
    short frame_duration;
    unsigned char unknown_14e[2];
    AnimationSequenceFrame *render_frame;
    void *aux_sprite;
    AnimationSequenceFrame *collision_frame;
    AnimationSequenceBlock *sequence_block;
    AnimationSequenceMap *action_tree;
    unsigned int *wave_handles;
    void *owner_fighter;
    CharacterObjectEffectEmitter *related_object;
    CharacterObjectEffectEmitter *opponent;
    short state_174;
    unsigned char unknown_176[6];
    unsigned char state_17c;
    unsigned char unknown_17d[3];
    int collision_result;
    unsigned char remaining_hits;
    unsigned char unknown_185[0x1bb];
    float *spawn_params;
    short state_344;
    unsigned char unknown_346[2];
    unsigned char *owner_character;
    unsigned char unknown_34c[0x18];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    short work_short_3;
    short work_short_4;
    unsigned char unknown_36e[2];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    float work_float_3;
    float work_float_4;
    short graze_count;
    short work_short_5;

    float &velocity_x()
    {
        return *reinterpret_cast<float *>(
            reinterpret_cast<unsigned char *>(this) + 0xf4);
    }
    float &velocity_y()
    {
        return *reinterpret_cast<float *>(
            reinterpret_cast<unsigned char *>(this) + 0xf8);
    }
    AnimationObjectBase *motion_core()
    {
        return reinterpret_cast<AnimationObjectBase *>(
            reinterpret_cast<unsigned char *>(this) + 4);
    }
    CharacterObjectEffectEmitter *effect_emitter()
    {
        return reinterpret_cast<CharacterObjectEffectEmitter *>(this);
    }
};

typedef char ReimuObjectActionEntry_state174_offset[
    offsetof(ReimuObjectActionEntryView, state_174) == 0x174 ? 1 : -1];
typedef char ReimuObjectActionEntry_state344_offset[
    offsetof(ReimuObjectActionEntryView, state_344) == 0x344 ? 1 : -1];
typedef char ReimuObjectActionEntry_action_offset[
    offsetof(ReimuObjectActionEntryView, current_action) == 0x13c ? 1 : -1];
typedef char ReimuObjectActionEntry_heading_offset[
    offsetof(ReimuObjectActionEntryView, spawn_params) == 0x340 ? 1 : -1];
typedef char ReimuObjectActionEntry_owner_offset[
    offsetof(ReimuObjectActionEntryView, owner_character) == 0x348 ? 1 : -1];
typedef char ReimuObjectActionEntry_state370_offset[
    offsetof(ReimuObjectActionEntryView, work_float_0) == 0x370 ? 1 : -1];
typedef char ReimuObjectActionEntry_size[
    sizeof(ReimuObjectActionEntryView) == 0x388 ? 1 : -1];

__forceinline static float unsigned_random_as_float(int limit)
{
    return static_cast<float>(
        static_cast<unsigned int>(selector_random_roll(limit)));
}

void ReimuObjectActionEntryView::initialize_action_entry()
{
    velocity_x() = 0.0f;
    velocity_y() = 0.0f;
    work_float_0 = 0.0f;
    work_float_1 = 0.0f;
    work_float_2 = 0.0f;
    work_float_3 = 0.0f;
    graze_count = 0;
    work_float_4 = 0.0f;
    work_short_5 = 0;
    remaining_hits = 0;
    work_short_0 = 0;
    work_short_1 = 0;
    work_short_2 = 0;
    work_short_3 = 0;
    work_short_4 = 0;

    float *shared_parameters;
    switch (current_action) {
    case 800:
        remaining_hits = 1;
        goto angle_and_positive_sequence;
    case 801:
        shared_parameters = spawn_params;
        remaining_hits = 3;
        if (shared_parameters[3] != 0.0f)
            remaining_hits = 6;
        goto zero_scales_angle_and_positive_sequence;
    case 804:
        remaining_hits = 5;
angle_and_positive_sequence:
        sprite_state.rotation_z = spawn_params[0];
        if (spawn_params[2] > 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        return;
    case 807:
        sprite_state.scale_x = 1.5f;
        remaining_hits = 1;
        sprite_state.scale_y = 1.5f;
        sprite_state.rotation_z = 0.0f;
        sprite_state.rotation_x = 75.0f;
        if (spawn_params[2] > 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        return;
    case 808:
        sprite_state.scale_x = 2.5f;
        remaining_hits = 1;
        sprite_state.scale_y = 2.5f;
        sprite_state.rotation_z = 0.0f;
        sprite_state.rotation_x = 75.0f;
        if (spawn_params[2] > 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        return;
    case 810:
        shared_parameters = spawn_params;
        state_17c = 0;
        remaining_hits = 2;
zero_scales_angle_and_positive_sequence:
        sprite_state.scale_x = 0.0f;
        sprite_state.scale_y = 0.0f;
        sprite_state.rotation_z = shared_parameters[0];
        if (shared_parameters[2] > 0.0f) {
            select_sequence(static_cast<int>(shared_parameters[2]));
            sprite_state.scale_x = 1.0f;
            sprite_state.scale_y = 1.0f;
        }
        return;
    case 811:
        state_17c = 4;
        remaining_hits = 1;
        sprite_state.rotation_z = spawn_params[0];
        if (spawn_params[2] > 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0) {
            float payload[3] = {sprite_state.rotation_z, 0.0f, 1.0f};
            reinterpret_cast< ::ReimuObject *>(this)->spawn_parented_related_object(
                811, sprite_state.position_x, sprite_state.position_y,
                static_cast<unsigned char>(sprite_state.facing),
                1, reinterpret_cast<const unsigned *>(payload), 3);
        }
        if (sequence_index == 4) {
            sprite_state.scale_x = unsigned_random_as_float(20) * 0.01f + 1.0f;
            sprite_state.scale_y = unsigned_random_as_float(20) * 0.01f + 1.0f;
        }
        return;
    case 812:
        state_17c = 8;
        sprite_state.rotation_z = spawn_params[0];
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0) {
            remaining_hits = 1;
            sprite_state.scale_x = 0.0f;
            sprite_state.scale_y = 0.0f;
        }
        if (sequence_index == 2) {
            remaining_hits = 1;
            work_float_0 = 13.0f;
        }
        return;
    case 815:
        state_17c = 1;
        sprite_state.rotation_z = -spawn_params[0];
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 3) {
            remaining_hits = 2;
            if (*reinterpret_cast<signed char *>(owner_character + 0x605) >= 1)
                remaining_hits = 3;
            if (*reinterpret_cast<signed char *>(owner_character + 0x605) >= 4)
                remaining_hits = 4;
        }
        return;
    case 816:
        state_17c = 5;
        sprite_state.rotation_z = spawn_params[0];
        if (spawn_params[2] > 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0) {
            effect_emitter()->ping_pong_phase_113 = 0;
            velocity_x() = -30.0f;
        }
        if (sequence_index == 4) {
            effect_emitter()->ping_pong_phase_113 = 0;
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
        }
        return;
    case 817:
        state_17c = 9;
        if (spawn_params[2] > 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0) {
            float payload[3] = {0.0f, 0.0f, 2.0f};
            reinterpret_cast< ::ReimuObject *>(this)->spawn_parented_related_object(
                817, sprite_state.position_x, sprite_state.position_y,
                static_cast<unsigned char>(sprite_state.facing),
                1, reinterpret_cast<const unsigned *>(payload), 3);
        }
        if (sequence_index == 3)
            work_float_0 = 255.0f;
        if (sequence_index == 4) {
            collision_result = 0;
            work_float_0 = 1.0f;
            remaining_hits = 5;
        }
        if (sequence_index == 8) {
            float const scale = unsigned_random_as_float(5) * 0.1f + 0.5f;
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            work_float_0 = unsigned_random_as_float(10) + 5.0f;
            work_float_1 = unsigned_random_as_float(5) + 4.0f;
            if (static_cast<unsigned int>(selector_random_roll(100)) <= 50)
                work_float_1 = -work_float_1;
            sprite_state.rotation_z = unsigned_random_as_float(360);
        }
        if (sequence_index == 9) {
            velocity_x() = spawn_params[1];
            float payload[3] = {0.0f, 0.0f, 2.0f};
            reinterpret_cast< ::ReimuObject *>(this)->spawn_parented_related_object(
                817, sprite_state.position_x, sprite_state.position_y,
                static_cast<unsigned char>(sprite_state.facing),
                1, reinterpret_cast<const unsigned *>(payload), 3);
        }
        return;
    case 821:
        state_17c = 6;
        remaining_hits = 1;
        sprite_state.rotation_z = spawn_params[0];
        if (spawn_params[2] > 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        return;
    case 822:
        state_17c = 10;
        sprite_state.rotation_z = spawn_params[0];
        if (spawn_params[2] > 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0)
            remaining_hits = *reinterpret_cast<signed char *>(owner_character + 0x60e) >= 4;
        if (sequence_index == 1)
            effect_emitter()->ping_pong_phase_113 = 0;
        if (sequence_index == 4) {
            sprite_state.rotation_z = unsigned_random_as_float(360);
            float const scale = unsigned_random_as_float(100) * 0.01f + 0.5f;
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            work_float_0 = unsigned_random_as_float(20) - 10.0f;
        }
        if (sequence_index == 5 || sequence_index == 6) {
            float const scaled_y = unsigned_random_as_float(40) * 0.1f;
            velocity_y() = scaled_y + 2.0f;
            sprite_state.scale_y = sprite_state.scale_x =
                unsigned_random_as_float(50) * 0.01f + 0.5f;
        }
        return;
    case 825:
        remaining_hits = 1;
        sprite_state.rotation_z = -spawn_params[0];
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        return;
    case 848:
        sprite_state.rotation_z = spawn_params[0];
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 3 || sequence_index == 4) {
            sprite_state.rotation_x = static_cast<float>(35 * sprite_state.facing);
            sprite_state.rotation_y = 75.0f;
        }
        return;
    case 850:
        work_short_0 = 1;
        remaining_hits = 1;
        sprite_state.scale_x = 0.1f;
        sprite_state.scale_y = 0.1f;
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        return;
    case 851:
        remaining_hits = 99;
        if (spawn_params[0] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[0]));
        return;
    case 852:
        remaining_hits = 5;
        sprite_state.scale_x = 2.0f;
        sprite_state.scale_y = 2.0f;
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        return;
    case 853:
        sprite_state.scale_x = 0.1f;
        work_short_0 = 1;
        sprite_state.scale_y = 0.1f;
        work_short_1 = 1500;
        remaining_hits = 1;
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        return;
    case 854:
        work_short_1 = 1500;
        work_short_0 = 1;
        remaining_hits = 1;
        sprite_state.scale_x = 0.1f;
        sprite_state.scale_y = 0.1f;
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        return;
    case 855:
        sprite_state.scale_x = 0.0f;
        sprite_state.scale_y = 0.0f;
        return;
    case 856:
        if (spawn_params[0] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[0]));
        if (sequence_index == 0)
            remaining_hits = 99;
        if (sequence_index == 2)
            remaining_hits = 1;
        return;
    case 858:
        remaining_hits = 2;
        sprite_state.rotation_z = spawn_params[1];
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0)
            reinterpret_cast<CharacterObject *>(this)->replace_secondary_animation(992, 60.0f, 20, 1, 2);
        return;
    case 859:
        sprite_state.scale_x = 1.5f;
        remaining_hits = 99;
        sprite_state.scale_y = 1.5f;
        return;
    case 860:
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        return;
    case 861: {
        float const speed = static_cast<float>(
            static_cast<float>(mt19937_next_u32() % 20) + 40.0f);
        spawn_params[1] = speed;
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        return;
    }
    case 866:
        state_344 = 1;
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        switch (sequence_index) {
        case 2:
            sprite_state.rotation_z = unsigned_random_as_float(360);
            break;
        }
        return;
    case 869:
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        state_344 = 1;
        switch (sequence_index) {
        case 0:
            work_float_0 = 0.2f;
            work_float_1 = 360.0f;
            work_float_2 = 10.0f;
            break;
        case 2:
            sprite_state.rotation_z = unsigned_random_as_float(360);
            break;
        case 3:
            sprite_state.rotation_z = spawn_params[0];
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
            remaining_hits = 1;
            break;
        case 5:
            work_float_0 = 10.0f - unsigned_random_as_float(20);
            // The target writes +120 twice, with an RNG call between them.
            sprite_state.scale_y = unsigned_random_as_float(10) * 0.1f + 0.5f;
            sprite_state.scale_y = unsigned_random_as_float(10) * 0.1f + 0.5f;
            break;
        }
        return;
    case 900:
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        switch (sequence_index) {
        case 0: case 1: {
            sprite_state.rotation_z = spawn_params[0];
            float payload[3] = {0.0f, 0.0f, 2.0f};
            remaining_hits = 1;
            reinterpret_cast< ::ReimuObject *>(this)->spawn_unparented_related_object(
                900, sprite_state.position_x, sprite_state.position_y,
                static_cast<unsigned char>(sprite_state.facing),
                1, reinterpret_cast<const unsigned *>(payload), 3);
            break;
        }
        }
        return;
    case 901:
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        switch (sequence_index) {
        case 0:
            work_float_0 = 15.0f;
            break;
        case 1: {
            velocity_y() = 15.0f;
            remaining_hits = 1;
            velocity_x() = static_cast<float>(
                lookup_orientation_cosine_quantized_abs(-spawn_params[0]) * 5.0);
            velocity_y() = static_cast<float>(
                lookup_orientation_sine_quantized_abs(-spawn_params[0]) * 2.0 + velocity_y());
            work_float_0 = unsigned_random_as_float(40) * 0.1f - 2.0f;
            state_174 = static_cast<short>(spawn_params[1]);
            break;
        }
        case 5: {
            float const scale = unsigned_random_as_float(10) * 0.1f + 0.5f;
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            break;
        }
        }
        return;
    case 902:
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        switch (sequence_index) {
        case 0: case 1:
            work_float_0 = 1.0f;
            break;
        case 2: {
            sprite_state.rotation_z = spawn_params[0];
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
            float payload[3] = {0.0f, 0.0f, 3.0f};
            remaining_hits = 1;
            reinterpret_cast< ::ReimuObject *>(this)->spawn_unparented_related_object(
                902, sprite_state.position_x, sprite_state.position_y,
                static_cast<unsigned char>(sprite_state.facing),
                1, reinterpret_cast<const unsigned *>(payload), 3);
            break;
        }
        }
        return;
    case 903:
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        switch (sequence_index) {
        case 0: case 1: case 2: {
            sprite_state.scale_y = sprite_state.scale_x =
                unsigned_random_as_float(10) * 0.1f + 1.0f;
            remaining_hits = 1;
            break;
        }
        case 3: case 4: case 5: {
            sprite_state.scale_y = sprite_state.scale_x =
                unsigned_random_as_float(15) * 0.1f + 0.5f;
            sprite_state.rotation_z = unsigned_random_as_float(360);
            break;
        }
        }
        return;
    case 904:
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        switch (sequence_index) {
        case 0: case 1: case 2: {
            sprite_state.scale_y = sprite_state.scale_x =
                unsigned_random_as_float(10) * 0.1f + 1.0f;
            remaining_hits = 1;
            break;
        }
        case 3: case 4: case 5: {
            sprite_state.scale_y = sprite_state.scale_x =
                unsigned_random_as_float(15) * 0.1f + 0.5f;
            sprite_state.rotation_z = unsigned_random_as_float(360);
            break;
        }
        }
        return;
    case 905:
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        switch (sequence_index) {
        case 0:
            work_float_0 = 1.0f;
            break;
        case 2:
            sprite_state.rotation_z = spawn_params[0];
            break;
        case 3:
            sprite_state.rotation_z = spawn_params[0];
            break;
        case 4:
            sprite_state.rotation_z = spawn_params[0];
            spawn_params[0] = -atan2_degrees(
                static_cast<float>((opponent->position_y + 100.0) - sprite_state.position_y),
                static_cast<float>(sprite_state.facing) *
                    (opponent->position_x - sprite_state.position_x));
            remaining_hits = 1;
            break;
        case 5:
            sprite_state.rotation_z = spawn_params[0];
            break;
        }
        return;
    case 906:
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        switch (sequence_index) {
        case 0:
            work_float_0 = 1.0f;
            break;
        case 2:
            sprite_state.rotation_z = spawn_params[0];
            break;
        case 3:
            sprite_state.rotation_z = spawn_params[0];
            break;
        case 4:
            effect_emitter()->ping_pong_phase_113 = 0;
            sprite_state.rotation_z = spawn_params[0];
            break;
        case 5:
            sprite_state.rotation_z = spawn_params[0];
            break;
        }
        return;
    case 907:
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        switch (sequence_index) {
        case 0:
            work_float_0 = 1.0f;
            break;
        case 2:
            sprite_state.rotation_z = spawn_params[0];
            break;
        case 3:
            sprite_state.rotation_z = spawn_params[0];
            break;
        case 4:
            sprite_state.rotation_z = spawn_params[0];
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
            remaining_hits = 1;
            break;
        }
        return;
    case 908:
        if (spawn_params[2] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[2]));
        switch (sequence_index) {
        case 0:
            work_float_0 = 1.0f;
            break;
        case 2:
            sprite_state.rotation_z = spawn_params[0];
            break;
        case 3:
            sprite_state.rotation_z = spawn_params[0];
            break;
        case 4:
            remaining_hits = 1;
            sprite_state.rotation_z = spawn_params[0];
            break;
        case 5:
            remaining_hits = 1;
            sprite_state.rotation_z = spawn_params[0];
            break;
        case 6:
            remaining_hits = 1;
            sprite_state.rotation_z = spawn_params[0];
            break;
        case 7:
            remaining_hits = 1;
            sprite_state.rotation_z = spawn_params[0];
            break;
        case 8:
            sprite_state.rotation_z = spawn_params[0];
            break;
        case 9:
            sprite_state.rotation_z = spawn_params[0];
            break;
        }
        return;
    case 951:
        sprite_state.center_x = -45.0f;
        sprite_state.center_y = 45.0f;
        return;
    case 980:
        continue_action_980_596370();
        return;
    case 998:
        sprite_state.rotation_z = 0.0f;
        sprite_state.rotation_y = 60.0f;
        return;
    case 999:
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 4) {
            velocity_x() = spawn_params[0];
            velocity_y() = spawn_params[1];
        }
        return;
    default:
        return;
    }
}

} // namespace th105
