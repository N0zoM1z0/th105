#include "battle/AnimationSpriteState.hpp"
#include "battle/AnimationAuxiliarySprite.hpp"
#include "engine/AngleAtan2.hpp"
#include "characters/AnimationSequenceVirtuals.hpp"
#include "characters/CharacterObjectEffects.hpp"
#include "characters/CharacterObjectRuntime.hpp"

#include <stddef.h>

namespace th105 {

int __cdecl selector_random_roll(int limit);
unsigned int __cdecl mt19937_next_u32();
extern int g_battle_difficulty;

typedef AuxiliarySpriteRuntimeView YoumuObjectAuxRendererView;

class YoumuObjectActionEntryView {
public:
    virtual void scalar_delete_slot_00();
    virtual int set_action_sequence_and_finalize(short action, int sequence);
    virtual int set_action_and_finalize(short action);
    // Current primary slot +0x0C owns45C390: low16-bit value, four-byte slot.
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

    // Shared action980 continuation, independently matched at596370.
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
    AnimationSequenceFrame *frame_150;
    YoumuObjectAuxRendererView *aux_renderer_154;
    AnimationSequenceFrame *frame_158;
    AnimationSequenceBlock *sequence_block;
    AnimationSequenceMap *action_tree;
    unsigned int *wave_handles;
    void *owner_fighter;
    CharacterObjectEffectEmitter *related_object;
    CharacterObjectEffectEmitter *opponent;
    unsigned char unknown_174[8];
    unsigned char state_17c;
    unsigned char unknown_17d[3];
    int collision_result;
    unsigned char remaining_hits;
    unsigned char unknown_185[4];
    unsigned char state_189;
    unsigned char unknown_18a[0x1b6];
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
    CharacterObjectRuntime *motion_core()
    {
        return reinterpret_cast<CharacterObjectRuntime *>(
            reinterpret_cast<unsigned char *>(this) + 4);
    }
    CharacterObjectEffectEmitter *effect_emitter()
    {
        return reinterpret_cast<CharacterObjectEffectEmitter *>(this);
    }
};

typedef char YoumuObjectActionEntry_action_offset[
    offsetof(YoumuObjectActionEntryView, current_action) == 0x13c ? 1 : -1];
typedef char YoumuObjectActionEntry_frame_offset[
    offsetof(YoumuObjectActionEntryView, frame_150) == 0x150 ? 1 : -1];
typedef char YoumuObjectActionEntry_phase_offset[
    offsetof(YoumuObjectActionEntryView, collision_result) == 0x180 ? 1 : -1];
typedef char YoumuObjectActionEntry_heading_offset[
    offsetof(YoumuObjectActionEntryView, spawn_params) == 0x340 ? 1 : -1];
typedef char YoumuObjectActionEntry_owner_offset[
    offsetof(YoumuObjectActionEntryView, owner_character) == 0x348 ? 1 : -1];
typedef char YoumuObjectActionEntry_state370_offset[
    offsetof(YoumuObjectActionEntryView, work_float_0) == 0x370 ? 1 : -1];
typedef char YoumuObjectActionEntry_state384_offset[
    offsetof(YoumuObjectActionEntryView, graze_count) == 0x384 ? 1 : -1];
typedef char YoumuObjectActionEntry_size[
    sizeof(YoumuObjectActionEntryView) == 0x388 ? 1 : -1];

__forceinline static float unsigned_random_as_float(int limit)
{
    return static_cast<float>(
        static_cast<unsigned int>(selector_random_roll(limit)));
}

void YoumuObjectActionEntryView::initialize_action_entry()
{
    velocity_x() = 0.0f;
    velocity_y() = 0.0f;
    work_float_0 = 0.0f;
    work_float_1 = 0.0f;
    work_float_2 = 0.0f;
    work_float_3 = 0.0f;
    work_float_4 = 0.0f;
    graze_count = 0;
    work_short_5 = 0;
    remaining_hits = 0;
    work_short_0 = 0;
    work_short_1 = 0;
    work_short_2 = 0;
    work_short_3 = 0;
    work_short_4 = 0;

    //821 enters848 after its pointer load;812/854 enter before it.
    switch (current_action) {
    case 800: {
        remaining_hits = 1;
        sprite_state.rotation_z = spawn_params[0];
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 1) {
            work_float_2 = static_cast<float>(-atan2_degrees(
                static_cast<float>((opponent->position_y - sprite_state.position_y) + 100.0),
                (opponent->position_x - sprite_state.position_x) *
                    static_cast<float>(sprite_state.facing)));
            if (work_float_2 > spawn_params[4] + 10.0f)
                work_float_2 = spawn_params[4] + 10.0f;
            if (work_float_2 < spawn_params[4] - 10.0f)
                work_float_2 = spawn_params[4] - 10.0f;
            spawn_params[0] = work_float_2;
            work_float_2 = 0.0f;
            sprite_state.rotation_z = spawn_params[0];
        }
        return;
    }

    case 801: {
        remaining_hits = 1;
        sprite_state.rotation_z = spawn_params[0];
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0) {
            float payload[3] = {0.0f, 0.0f, 2.0f};
            effect_emitter()->spawn_unparented_related_object(
                801, sprite_state.position_x, sprite_state.position_y,
                static_cast<unsigned char>(sprite_state.facing),
                1, reinterpret_cast<const unsigned int *>(payload), 3);
        }
        return;
    }

    case 810: {
        sprite_state.rotation_y = -60.0f;
        sprite_state.rotation_x =
            static_cast<float>(30 * static_cast<int>(sprite_state.facing));
        state_17c = 0;
        remaining_hits = 1;
        unsigned char *const owner = owner_character;
        if (*reinterpret_cast<signed char *>(owner + 0x604) == 0) {
            work_short_0 = 30;
            velocity_x() = 2.0f;
        }
        if (*reinterpret_cast<signed char *>(owner + 0x604) >= 1) {
            work_short_0 = 50;
            velocity_x() = 3.0f;
        }
        if (*reinterpret_cast<signed char *>(owner + 0x604) >= 4) {
            velocity_x() = 4.0f;
            work_short_0 = 80;
            next_sequence_block();
            remaining_hits = 2;
        }
        return;
    }

    case 811:
        state_17c = 1;
        select_sequence(static_cast<int>(spawn_params[2]));
        return;
    case 812:
        state_17c = 2;
        select_sequence(static_cast<int>(spawn_params[2]));
        return;

    case 813:
        sprite_state.rotation_z = spawn_params[0];
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0) {
            float const scale = unsigned_random_as_float(50) * 0.01f + 0.5f;
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
        }
        if (sequence_index == 1) {
            sprite_state.rotation_z = unsigned_random_as_float(360);
            sprite_state.rotation_x =
                static_cast<float>(sprite_state.facing) * spawn_params[0];
            sprite_state.rotation_y = static_cast<float>(
                static_cast<unsigned int>(selector_random_roll(30) + 50));
        }
        return;

    case 815:
        state_17c = 4;
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0)
            remaining_hits = 1;
        if (sequence_index == 3)
            remaining_hits = 2;
        velocity_x() = spawn_params[0];
        velocity_y() = spawn_params[1];
        return;

    case 817: {
        float const scale = spawn_params[3];
        sprite_state.scale_x = scale;
        sprite_state.scale_y = scale;
        sprite_state.center_x = 220.0f;
        return;
    }

    case 818:
        sprite_state.rotation_z = spawn_params[0];
        state_17c = 7;
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0) {
            sprite_state.scale_x = 0.5f;
            sprite_state.scale_y = 0.5f;
            remaining_hits = 1;
        }
        if (sequence_index == 1) {
            sprite_state.rotation_z = unsigned_random_as_float(360);
            work_float_0 = 6.0f - unsigned_random_as_float(12);
            sprite_state.scale_x = 0.5f;
            sprite_state.scale_y = 0.5f;
        }
        if (sequence_index == 2) {
            float const scale = unsigned_random_as_float(10) * 0.1f + 0.5f;
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            sprite_state.rotation_z = unsigned_random_as_float(360);
        }
        return;

    case 820:
        remaining_hits = 1;
        sprite_state.rotation_z = spawn_params[0];
        select_sequence(static_cast<int>(spawn_params[2]));
        return;
    case 821:
        sprite_state.rotation_z = spawn_params[0];
        select_sequence(static_cast<int>(spawn_params[2]));
        return;

    case 823: {
        sprite_state.rotation_z = spawn_params[0];
        state_17c = 11;
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0) {
            motion_core()->set_oriented_components_f0_f4(
                spawn_params[0], spawn_params[1]);
            float payload[3] = {0.0f, 0.0f, 1.0f};
            remaining_hits = 1;
            effect_emitter()->spawn_unparented_related_object(
                823, sprite_state.position_x, sprite_state.position_y,
                static_cast<unsigned char>(sprite_state.facing),
                1, reinterpret_cast<const unsigned int *>(payload), 3);
        }
        if (sequence_index == 1)
            work_float_0 = 0.25f;
        if (sequence_index == 3) {
            float const scale = unsigned_random_as_float(10) * 0.1f + 0.25f;
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
        }
        if (sequence_index == 4) {
            sprite_state.rotation_z = unsigned_random_as_float(360);
            float const scale = unsigned_random_as_float(5) * 0.1f + 1.0f;
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
        }
        return;
    }

    case 848:
        select_sequence(static_cast<int>(spawn_params[2]));
        return;

    case 850:
        sprite_state.scale_x = 2.0f;
        sprite_state.scale_y = 2.0f;
        sprite_state.rotation_z = spawn_params[0];
        select_sequence(static_cast<int>(spawn_params[2]));
        return;

    case 851:
        state_344 = 1;
        select_sequence(static_cast<int>(spawn_params[2]));
        return;

    case 852:
        sprite_state.rotation_z = spawn_params[0];
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 1) {
            work_float_0 = unsigned_random_as_float(5) + 10.0f;
            float const scaled_random = unsigned_random_as_float(10) * 0.01f;
            work_float_1 = scaled_random + 0.4f;
        }
        return;

    case 853:
        state_344 = 1;
        sprite_state.rotation_z = spawn_params[0];
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 2)
            remaining_hits = 1;
        if (sequence_index == 3)
            sprite_state.scale_y = 3.0f;
        return;

    case 854:
        state_344 = 1;
        select_sequence(static_cast<int>(spawn_params[2]));
        return;


    case 855:
        state_344 = 1;
        sprite_state.rotation_z = spawn_params[0];
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 1) {
            work_float_0 = unsigned_random_as_float(5) + 10.0f;
            float const scaled_random = unsigned_random_as_float(10) * 0.01f;
            work_float_1 = scaled_random + 0.6f;
        }
        if (sequence_index == 2) {
            float const scaled_random = unsigned_random_as_float(10) * 0.1f;
            sprite_state.scale_y = scaled_random + 1.0f;
            sprite_state.scale_x =
                static_cast<float>(mt19937_next_u32()) + 0.75f;
        }
        return;

    case 856:
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 1) {
            sprite_state.rotation_z = unsigned_random_as_float(360);
            float const scaled_random = unsigned_random_as_float(10) * 0.1f;
            float const scale = scaled_random + 0.5f;
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            motion_core()->set_oriented_components_f0_f4(
                spawn_params[0], spawn_params[1]);
            work_float_0 = 3.0f - unsigned_random_as_float(6);
        }
        if (sequence_index == 2) {
            sprite_state.rotation_z = spawn_params[0];
            work_float_0 = 0.2f;
            float const scaled_x = unsigned_random_as_float(15) * 0.1f;
            sprite_state.scale_x = scaled_x + 0.5f;
            float const scaled_y = unsigned_random_as_float(5) * 0.1f;
            sprite_state.scale_y = scaled_y + 0.1f;
            reinterpret_cast<AnimationAuxiliarySpriteOwnerView *>(this)->
                replace_auxiliary_sprite(991);
            aux_renderer_154->field_f8 = 10.0f;
            aux_renderer_154->field_fc = 10.0f;
            aux_renderer_154->x_e8 = sprite_state.position_x;
            aux_renderer_154->y_ec = sprite_state.position_y;
            aux_renderer_154->facing = sprite_state.facing;
        }
        if (sequence_index == 4)
            remaining_hits = 1;
        return;

    case 857:
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0)
            remaining_hits = 1;
        if (sequence_index == 4) {
            sprite_state.rotation_z = unsigned_random_as_float(360);
            float const scaled_random = unsigned_random_as_float(100) * 0.01f;
            float const scale = scaled_random + 0.5f;
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            motion_core()->set_oriented_components_f0_f4(
                spawn_params[0], spawn_params[1]);
            work_float_0 = static_cast<float>(
                5.0 - unsigned_random_as_float(10));
        }
        return;

    case 899:
        sprite_state.rotation_z = spawn_params[0];
        select_sequence(static_cast<int>(spawn_params[2]));
        state_189 = 1;
        if (sequence_index == 1)
            velocity_y() = 4.0f;
        if (sequence_index == 4) {
            sprite_state.rotation_z = unsigned_random_as_float(360);
            sprite_state.rotation_x =
                static_cast<float>(sprite_state.facing) * spawn_params[0];
            sprite_state.rotation_y = static_cast<float>(
                static_cast<unsigned int>(selector_random_roll(30) + 50));
        }
        return;

    case 900:
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0 || sequence_index == 1) {
            velocity_y() = 0.0f;
            sprite_state.rotation_z = spawn_params[0];
        }
        if (sequence_index == 2) {
            remaining_hits = 1;
            sprite_state.rotation_z = spawn_params[0];
        }
        if (sequence_index == 5) {
            sprite_state.rotation_z = unsigned_random_as_float(360);
            float const scale = unsigned_random_as_float(50) * 0.01f + 0.75f;
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            work_float_1 = unsigned_random_as_float(50) * 0.1f - 2.5f;
        }
        return;

    case 901:
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 1) {
            sprite_state.rotation_z = unsigned_random_as_float(360);
            float const scaled_random =
                static_cast<float>(unsigned_random_as_float(10) * 0.1f);
            float const scale = scaled_random + 0.5f;
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            motion_core()->set_oriented_components_f0_f4(
                spawn_params[0], spawn_params[1]);
            work_float_0 =
                static_cast<float>(3.0 - unsigned_random_as_float(6));
        }
        if (sequence_index == 2)
            sprite_state.rotation_z = spawn_params[0];
        if (sequence_index == 3) {
            double const horizontal_random =
                unsigned_random_as_float(80) - 40.0;
            sprite_state.rotation_x = static_cast<float>(
                horizontal_random *
                static_cast<double>(sprite_state.facing));
            sprite_state.rotation_y = static_cast<float>(
                unsigned_random_as_float(80) - 40.0);
            remaining_hits = 1;
        }
        if (sequence_index == 4) {
            double const horizontal_random =
                unsigned_random_as_float(80) - 40.0;
            sprite_state.rotation_x = static_cast<float>(
                horizontal_random *
                static_cast<double>(sprite_state.facing));
            sprite_state.rotation_y = static_cast<float>(
                unsigned_random_as_float(80) - 40.0);
            remaining_hits = 1;
        }
        if (sequence_index == 6) {
            switch (g_battle_difficulty) {
            case 3:
                work_short_1 = 15;
                work_short_2 = 12;
                break;
            case 2:
                work_short_1 = 20;
                work_short_2 = 10;
                break;
            case 1:
                work_short_1 = 25;
                work_short_2 = 7;
                break;
            case 0:
                work_short_1 = 30;
                work_short_2 = 4;
                break;
            default:
                break;
            }
        }
        if (sequence_index == 7) {
            remaining_hits = 1;
            sprite_state.rotation_z = spawn_params[0];
        }
        return;

    case 902:
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 1) {
            sprite_state.rotation_z = unsigned_random_as_float(360);
            float const scaled_random = unsigned_random_as_float(100) * 0.01f;
            float const scale = scaled_random + 0.5f;
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            motion_core()->set_oriented_components_f0_f4(
                spawn_params[0], spawn_params[1]);
            unsigned int const decay_roll =
                static_cast<unsigned int>(selector_random_roll(6));
            work_float_0 = 3.0f - static_cast<float>(decay_roll);
            remaining_hits = 1;
        }
        if (sequence_index == 2) {
            sprite_state.rotation_z = spawn_params[0];
            work_float_0 = 0.2f;
            float const scaled_x = unsigned_random_as_float(15) * 0.1f;
            sprite_state.scale_x = scaled_x + 0.5f;
            float const scaled_y = unsigned_random_as_float(5) * 0.1f;
            sprite_state.scale_y = scaled_y + 0.1f;
            reinterpret_cast<AnimationAuxiliarySpriteOwnerView *>(this)->
                replace_auxiliary_sprite(991);
            aux_renderer_154->field_f8 = 10.0f;
            aux_renderer_154->field_fc = 10.0f;
            aux_renderer_154->x_e8 = sprite_state.position_x;
            aux_renderer_154->y_ec = sprite_state.position_y;
            aux_renderer_154->facing = sprite_state.facing;
        }
        if (sequence_index == 4)
            remaining_hits = 1;
        if (sequence_index == 6)
            remaining_hits = 1;
        if (sequence_index == 10) {
            sprite_state.rotation_z = unsigned_random_as_float(360);
            float const scaled_random = unsigned_random_as_float(100) * 0.01f;
            float const scale = scaled_random + 0.5f;
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            motion_core()->set_oriented_components_f0_f4(
                spawn_params[0], spawn_params[1]);
            unsigned int const decay_roll =
                static_cast<unsigned int>(selector_random_roll(10));
            work_float_0 = 5.0f - static_cast<float>(decay_roll);
            remaining_hits = 1;
        }
        return;

    case 930:
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0) {
            sprite_state.rotation_z = spawn_params[0];
            sprite_state.scale_x = 20.0f;
            sprite_state.scale_y = 0.1f;
        }
        if (sequence_index == 2) {
            sprite_state.rotation_z = spawn_params[0];
            motion_core()->set_oriented_components_f0_f4(
                spawn_params[0], spawn_params[1]);
            remaining_hits = 1;
        }
        if (sequence_index == 3) {
            sprite_state.rotation_z = spawn_params[0];
            motion_core()->set_oriented_components_f0_f4(
                spawn_params[0], spawn_params[1]);
            remaining_hits = 1;
        }
        if (sequence_index == 6)
            work_float_0 = 0.5f;
        return;

    case 980:
        continue_action_980_596370();
        return;

    case 999:
        select_sequence(static_cast<int>(spawn_params[2]));
        if (sequence_index == 0) {
            velocity_x() = spawn_params[0];
            velocity_y() = spawn_params[1];
        }
        if (sequence_index == 3)
            velocity_y() = -3.0f;
        return;

    default:
        return;
    }
}

} // namespace th105
