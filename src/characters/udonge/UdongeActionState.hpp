#pragma once
#include <stddef.h>

namespace th105 {
class UdongeActionStateView;
extern int g_battle_difficulty;
unsigned __cdecl udonge_random(int);
unsigned __cdecl udonge_random_u32();
float __cdecl udonge_atan(float, float);
float __cdecl udonge_tangent(float);
float __cdecl udonge_sine(float);
float __cdecl udonge_cosine(float);
float __fastcall udonge_surface(UdongeActionStateView *);
unsigned char __fastcall udonge_on_surface(UdongeActionStateView *);
struct UdongeActionScratch { void reset(); };

// Partial receiver; never instantiate as a recovered complete Character.
class UdongeActionStateView {
public:
    virtual void scalar_delete_slot_00();
    virtual int set_action_sequence_and_finalize(short, int);
    virtual int set_action_and_finalize(short);
    virtual int select_sequence(int);
    virtual int reset_sequence();
    virtual unsigned char next_sequence_block();
    virtual int previous_sequence_block();
    virtual int set_sequence_frame(short);

    void dispatch_character_wave_handle(unsigned);
    void dispatch_action_state_vslot28();
    unsigned char landing();
    int crossed();
    unsigned char advance();
    void zero_motion();
    void event(unsigned);
    void flip();
    unsigned char directional(int);
    void layout(float);
    int spawn(int, float, float, signed char, int, const void *, int);
    void effect(int, float, float, unsigned char, int);
    void counter(short, int);
    int charge_card_gauge(int);
    void texture(signed char, short);
    void finalize(int);
    void copy_health();
    void sequence_window(signed char, int, int);
    void secondary_cycle();
    void common_update();

    __forceinline bool entry(short seq) {
        return !sequence_time && !frame_timer && !frame_index && sequence_index == seq;
    }
    __forceinline void reset_action_scratch() {
        reinterpret_cast<UdongeActionScratch *>(reinterpret_cast<unsigned char *>(this) + 4)->reset();
    }
    __forceinline void spawn_offset(int object, int xoff, double height, float *p, int count, int layer = 1) {
        spawn(
            object,
            xoff == 0 ? position_x
                : xoff < 0 ? static_cast<float>(position_x - (-xoff * facing))
                           : static_cast<float>(xoff * facing + position_x),
            height == 0.0 ? position_y
                : height < 0.0 ? static_cast<float>(position_y - (-height))
                               : static_cast<float>(position_y + height),
            facing,
            layer,
            p,
            count);
    }
    __forceinline void idle_motion() {
        if (!landing_slide) {
            zero_motion();
        } else {
            if (velocity_x > 0.0f) {
                velocity_x = static_cast<float>(velocity_x - 0.5);
                if (velocity_x < 0.0f) {
                    zero_motion();
                    landing_slide = 0;
                }
            }
            if (velocity_x < 0.0f) {
                velocity_x = static_cast<float>(velocity_x + 0.5);
                if (velocity_x > 0.0f) {
                    zero_motion();
                    landing_slide = 0;
                }
            }
        }
    }
    __forceinline void face_without_velocity() {
        if (position_x > opponent->position_x) facing = -1;
        if (position_x < opponent->position_x) facing = 1;
    }
    __forceinline void dash_dust(bool reverse) {
        effect(
            124,
            static_cast<float>(position_x + 50.0 - static_cast<float>(udonge_random_u32() % 100u)),
            static_cast<float>(static_cast<float>(udonge_random_u32() % 200u) + position_y),
            reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing),
            1);
    }
    __forceinline void dash_effects(bool reverse, double height, bool ahead) {
        effect(
            125,
            ahead ? static_cast<float>(80 * facing + position_x) : position_x,
            static_cast<float>(position_y + height),
            reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing),
            1);
        effect(
            126,
            position_x,
            static_cast<float>(position_y + height),
            reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing),
            1);
        event(31);
    }
    __forceinline void aim_to_peer() {
        float dx = static_cast<float>((opponent->position_x - position_x) * static_cast<signed char>(facing));
        work_float_2 = -udonge_atan(opponent->position_y - position_y, dx);
    }
    __forceinline void fan800(int xoff, double height, bool aimed) {
        float p[3];
        if (aimed) work_float_2 = static_cast<float>((static_cast<float>(udonge_random(9)) - 4.0) + work_float_2);
        else work_float_2 = static_cast<float>(static_cast<float>(udonge_random(9)) - 4.0);
        p[0] = work_float_2; p[1] = 25.0f; p[2] = 0.0f; spawn_offset(800, xoff, height, p, 3);
        p[2] = 1.0f; spawn_offset(800, xoff, height, p, 3);
        p[0] = static_cast<float>(work_float_2 + 5.0); p[2] = 4.0f; spawn_offset(800, xoff, height, p, 3);
        p[0] = static_cast<float>(work_float_2 - 5.0); p[2] = 4.0f; spawn_offset(800, xoff, height, p, 3);
        p[0] = static_cast<float>(work_float_2 + 10.0); p[2] = 4.0f; spawn_offset(800, xoff, height, p, 3);
        p[0] = static_cast<float>(work_float_2 - 10.0); p[2] = 4.0f; spawn_offset(800, xoff, height, p, 3);
        charge_card_gauge(10);
    }
    __forceinline void aim_short(short lo, short hi) {
        float dx = static_cast<float>((opponent->position_x - position_x) * static_cast<signed char>(facing));
        work_short_2 = static_cast<short>(-static_cast<short>(static_cast<int>(udonge_atan(opponent->position_y - position_y, dx))));
        if (work_short_2 < lo) work_short_2 = lo;
        if (work_short_2 > hi) work_short_2 = hi;
    }
    __forceinline void fan801(int xoff, double height, bool charged, bool air = false) {
        float p[3]; p[0] = static_cast<float>(work_short_2); p[1] = 5.0f; p[2] = charged ? 7.0f : 0.0f;
        spawn_offset(801, xoff, height, p, 3); p[2] = 4.0f; spawn_offset(801, xoff, height, p, 3);
        p[0] = static_cast<float>(work_short_2 + (charged ? 45.0 : 15.0)); p[2] = charged ? 9.0f : 8.0f; spawn_offset(801, xoff, height, p, 3);
        p[0] = static_cast<float>(work_short_2 - (charged ? 45.0 : 15.0)); p[2] = charged ? 9.0f : 8.0f; spawn_offset(801, xoff, height, p, 3);
        if (air) { dispatch_character_wave_handle(3); velocity_x = -6.0f; velocity_y = 5.0f; acceleration_y = 0.6f; charge_card_gauge(50); }
        else { charge_card_gauge(50); dispatch_character_wave_handle(3); }
    }
    __forceinline void expand_cone() {
        if (work_float_0 > 0.0f) {
            field_7b0 += work_float_0;
            work_float_0 = static_cast<float>(work_float_0 - static_cast<double>(0.2f));
            if (work_float_0 < 0.25f) work_float_0 = 0.25f;
        }
    }
    __forceinline void spawn_at_peer(int object, float *p) {
        spawn(object, opponent->position_x, static_cast<float>(opponent->position_y + 100.0), facing, 1, p, 3);
    }
    __forceinline bool peer_in_cone() {
        if (facing == 1 && opponent->position_x > position_x &&
            opponent->position_y < udonge_tangent(field_7b0) * (opponent->position_x - position_x) + position_y &&
            opponent->position_y > udonge_tangent(-field_7b0) * (opponent->position_x - position_x) + position_y)
            return true;
        if (facing == -1 && opponent->position_x < position_x &&
            opponent->position_y < udonge_tangent(field_7b0) * (position_x - opponent->position_x) + position_y &&
            opponent->position_y > udonge_tangent(-field_7b0) * (position_x - opponent->position_x) + position_y)
            return true;
        return false;
    }
    __forceinline void beam_pair826(float *p) {
        spawn(826, position_x, position_y, facing, 1, p, 3);
        spawn(826, position_x, position_y, static_cast<unsigned char>(-static_cast<signed char>(facing)), 1, p, 3);
    }
    __forceinline void begin_beams826(bool diagonal) {
        work_short_0 = 0; work_float_0 = 0.0f; work_float_1 = 40.0f;
        dispatch_character_wave_handle(19); counter(200, 120); charge_card_gauge(50); collision_result = 1;
        float p[3];
        if (diagonal) {
            p[0] = -45.0f; p[1] = 0.0f; p[2] = 1.0f; beam_pair826(p);
            p[0] = 45.0f; p[1] = 0.0f; p[2] = 1.0f; beam_pair826(p);
            if (skill_level_7 >= 4) {
                p[1] = 0.0f; p[2] = 1.0f; p[0] = 90.0f; spawn_offset(826, 0, 0.0, p, 3);
                p[0] = 90.0f; spawn(826, position_x, position_y, static_cast<unsigned char>(-static_cast<signed char>(facing)), 1, p, 3);
            }
        } else {
            p[0] = 0.0f; p[1] = 0.0f; p[2] = 1.0f; beam_pair826(p);
            if (skill_level_7 >= 4) {
                p[0] = -45.0f; p[1] = 0.0f; p[2] = 1.0f; beam_pair826(p);
                p[0] = 45.0f; p[1] = 0.0f; p[2] = 1.0f; beam_pair826(p);
            }
        }
        p[2] = 5.0f; spawn_offset(826, 0, 100.0, p, 3);
    }
    __forceinline void spell_flash(int xoff, double height, int window) {
        pending_time_stop = 40; event(23);
        effect(
            115,
            xoff < 0 ? static_cast<float>(position_x - (-xoff * static_cast<signed char>(facing)))
                : xoff ? static_cast<float>(xoff * static_cast<signed char>(facing) + position_x) : position_x,
            static_cast<float>(position_y + height),
            facing,
            1);
        sequence_window(0, window, 60); secondary_cycle();
    }
    __forceinline void orbit900(float *p) {
        spawn(
            900,
            static_cast<float>(udonge_cosine(-p[0]) * 100.0 * static_cast<signed char>(facing) + position_x),
            static_cast<float>(udonge_sine(-p[0]) * 100.0 + position_y + 85.0),
            facing,
            1,
            p,
            3);
    }
    __forceinline void orbit852(float *p) {
        spawn(
            852,
            static_cast<float>(udonge_cosine(-p[0]) * 100.0 * static_cast<signed char>(facing) + position_x),
            static_cast<float>(udonge_sine(-p[0]) * 100.0 + (position_y + 130.0)),
            facing,
            1,
            p,
            4);
    }

    unsigned char unknown_004[0xe8];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char unknown_0fc[0x4];
    float acceleration_y;
    signed char facing;
    unsigned char unknown_105[0xe];
    unsigned char color_alpha;
    unsigned char unknown_114[0x18];
    float rotation_z;
    unsigned char unknown_130[0xc];
    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    unsigned char unknown_148[0x28];
    UdongeActionStateView *opponent;
    short health;
    unsigned char unknown_176[0xa];
    int collision_result;
    unsigned char remaining_hits;
    unsigned char unknown_185;
    short hit_stop;
    unsigned char unknown_188[0x2f6];
    signed char landing_slide;
    unsigned char byte_47f;
    unsigned char unknown_480[0x2];
    short spirit;
    unsigned char unknown_484[0x6];
    short pending_time_stop;
    short time_stop;
    unsigned char unknown_48e[0x1a];
    short melee_invulnerable_time;
    unsigned char unknown_4aa[0x2];
    short bullet_invulnerable_time;
    short graze_time;
    unsigned char unknown_4b0[0x8];
    int weather;
    float attack_multiplier;
    float damage_taken_multiplier;
    unsigned char unknown_4c4[0x142];
    signed char skill_level_2;
    unsigned char unknown_607[0x3];
    signed char skill_level_6;
    signed char skill_level_7;
    unsigned char unknown_60c[0x49];
    unsigned char byte_655;
    unsigned char unknown_656[0x5e];
    int input_horizontal;
    int input_vertical;
    int input_a;
    int input_b;
    int input_c;
    int input_d;
    unsigned char unknown_6cc[0x60];
    signed char fighter_category;
    unsigned char unknown_72d[0x3];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    short work_short_3;
    unsigned char unknown_738[0x4];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    unsigned char unknown_748[0x8];
    unsigned char work_flag_0;
    unsigned char work_flag_1;
    unsigned char unknown_752[0x12];
    short control_word_0;
    short control_word_1;
    short control_delay;
    short control_phase;
    short control_step;
    unsigned char unknown_76e[0x32];
    short default_center_x;
    short default_center_y;
    unsigned char unknown_7a4[0x2];
    short word_7a6;
    float field_7a8;
    short word_7ac;
    short word_7ae;
    float field_7b0;
    float field_7b4;
    int field_7b8;
};

typedef char check_udonge_x_ec[offsetof(UdongeActionStateView, position_x) == 0xec ? 1 : -1];
typedef char check_udonge_y_f0[offsetof(UdongeActionStateView, position_y) == 0xf0 ? 1 : -1];
typedef char check_udonge_velocity_x_f4[offsetof(UdongeActionStateView, velocity_x) == 0xf4 ? 1 : -1];
typedef char check_udonge_velocity_y_f8[offsetof(UdongeActionStateView, velocity_y) == 0xf8 ? 1 : -1];
typedef char check_udonge_acceleration_y_100[offsetof(UdongeActionStateView, acceleration_y) == 0x100 ? 1 : -1];
typedef char check_udonge_facing_104[offsetof(UdongeActionStateView, facing) == 0x104 ? 1 : -1];
typedef char check_udonge_byte_113[offsetof(UdongeActionStateView, color_alpha) == 0x113 ? 1 : -1];
typedef char check_udonge_field_12c[offsetof(UdongeActionStateView, rotation_z) == 0x12c ? 1 : -1];
typedef char check_udonge_action_id_13c[offsetof(UdongeActionStateView, current_action) == 0x13c ? 1 : -1];
typedef char check_udonge_sequence_index_13e[offsetof(UdongeActionStateView, sequence_index) == 0x13e ? 1 : -1];
typedef char check_udonge_frame_index_140[offsetof(UdongeActionStateView, frame_index) == 0x140 ? 1 : -1];
typedef char check_udonge_frame_timer_142[offsetof(UdongeActionStateView, frame_timer) == 0x142 ? 1 : -1];
typedef char check_udonge_time_counter_144[offsetof(UdongeActionStateView, sequence_time) == 0x144 ? 1 : -1];
typedef char check_udonge_fighter_170[offsetof(UdongeActionStateView, opponent) == 0x170 ? 1 : -1];
typedef char check_udonge_word_174[offsetof(UdongeActionStateView, health) == 0x174 ? 1 : -1];
typedef char check_udonge_field_180[offsetof(UdongeActionStateView, collision_result) == 0x180 ? 1 : -1];
typedef char check_udonge_byte_184[offsetof(UdongeActionStateView, remaining_hits) == 0x184 ? 1 : -1];
typedef char check_udonge_word_186[offsetof(UdongeActionStateView, hit_stop) == 0x186 ? 1 : -1];
typedef char check_udonge_byte_47e[offsetof(UdongeActionStateView, landing_slide) == 0x47e ? 1 : -1];
typedef char check_udonge_byte_47f[offsetof(UdongeActionStateView, byte_47f) == 0x47f ? 1 : -1];
typedef char check_udonge_word_482[offsetof(UdongeActionStateView, spirit) == 0x482 ? 1 : -1];
typedef char check_udonge_word_48a[offsetof(UdongeActionStateView, pending_time_stop) == 0x48a ? 1 : -1];
typedef char check_udonge_word_48c[offsetof(UdongeActionStateView, time_stop) == 0x48c ? 1 : -1];
typedef char check_udonge_word_4a8[offsetof(UdongeActionStateView, melee_invulnerable_time) == 0x4a8 ? 1 : -1];
typedef char check_udonge_word_4ac[offsetof(UdongeActionStateView, bullet_invulnerable_time) == 0x4ac ? 1 : -1];
typedef char check_udonge_word_4ae[offsetof(UdongeActionStateView, graze_time) == 0x4ae ? 1 : -1];
typedef char check_udonge_field_4b8[offsetof(UdongeActionStateView, weather) == 0x4b8 ? 1 : -1];
typedef char check_udonge_field_4bc[offsetof(UdongeActionStateView, attack_multiplier) == 0x4bc ? 1 : -1];
typedef char check_udonge_field_4c0[offsetof(UdongeActionStateView, damage_taken_multiplier) == 0x4c0 ? 1 : -1];
typedef char check_udonge_byte_606[offsetof(UdongeActionStateView, skill_level_2) == 0x606 ? 1 : -1];
typedef char check_udonge_byte_60a[offsetof(UdongeActionStateView, skill_level_6) == 0x60a ? 1 : -1];
typedef char check_udonge_byte_60b[offsetof(UdongeActionStateView, skill_level_7) == 0x60b ? 1 : -1];
typedef char check_udonge_byte_655[offsetof(UdongeActionStateView, byte_655) == 0x655 ? 1 : -1];
typedef char check_udonge_field_6b4[offsetof(UdongeActionStateView, input_horizontal) == 0x6b4 ? 1 : -1];
typedef char check_udonge_field_6b8[offsetof(UdongeActionStateView, input_vertical) == 0x6b8 ? 1 : -1];
typedef char check_udonge_field_6bc[offsetof(UdongeActionStateView, input_a) == 0x6bc ? 1 : -1];
typedef char check_udonge_field_6c0[offsetof(UdongeActionStateView, input_b) == 0x6c0 ? 1 : -1];
typedef char check_udonge_field_6c4[offsetof(UdongeActionStateView, input_c) == 0x6c4 ? 1 : -1];
typedef char check_udonge_field_6c8[offsetof(UdongeActionStateView, input_d) == 0x6c8 ? 1 : -1];
typedef char check_udonge_byte_72c[offsetof(UdongeActionStateView, fighter_category) == 0x72c ? 1 : -1];
typedef char check_udonge_word_730[offsetof(UdongeActionStateView, work_short_0) == 0x730 ? 1 : -1];
typedef char check_udonge_word_732[offsetof(UdongeActionStateView, work_short_1) == 0x732 ? 1 : -1];
typedef char check_udonge_word_734[offsetof(UdongeActionStateView, work_short_2) == 0x734 ? 1 : -1];
typedef char check_udonge_word_736[offsetof(UdongeActionStateView, work_short_3) == 0x736 ? 1 : -1];
typedef char check_udonge_field_73c[offsetof(UdongeActionStateView, work_float_0) == 0x73c ? 1 : -1];
typedef char check_udonge_field_740[offsetof(UdongeActionStateView, work_float_1) == 0x740 ? 1 : -1];
typedef char check_udonge_field_744[offsetof(UdongeActionStateView, work_float_2) == 0x744 ? 1 : -1];
typedef char check_udonge_byte_750[offsetof(UdongeActionStateView, work_flag_0) == 0x750 ? 1 : -1];
typedef char check_udonge_byte_751[offsetof(UdongeActionStateView, work_flag_1) == 0x751 ? 1 : -1];
typedef char check_udonge_word_764[offsetof(UdongeActionStateView, control_word_0) == 0x764 ? 1 : -1];
typedef char check_udonge_word_766[offsetof(UdongeActionStateView, control_word_1) == 0x766 ? 1 : -1];
typedef char check_udonge_word_768[offsetof(UdongeActionStateView, control_delay) == 0x768 ? 1 : -1];
typedef char check_udonge_word_76a[offsetof(UdongeActionStateView, control_phase) == 0x76a ? 1 : -1];
typedef char check_udonge_word_76c[offsetof(UdongeActionStateView, control_step) == 0x76c ? 1 : -1];
typedef char check_udonge_word_7a0[offsetof(UdongeActionStateView, default_center_x) == 0x7a0 ? 1 : -1];
typedef char check_udonge_word_7a2[offsetof(UdongeActionStateView, default_center_y) == 0x7a2 ? 1 : -1];
typedef char check_udonge_word_7a6[offsetof(UdongeActionStateView, word_7a6) == 0x7a6 ? 1 : -1];
typedef char check_udonge_field_7a8[offsetof(UdongeActionStateView, field_7a8) == 0x7a8 ? 1 : -1];
typedef char check_udonge_word_7ac[offsetof(UdongeActionStateView, word_7ac) == 0x7ac ? 1 : -1];
typedef char check_udonge_word_7ae[offsetof(UdongeActionStateView, word_7ae) == 0x7ae ? 1 : -1];
typedef char check_udonge_field_7b0[offsetof(UdongeActionStateView, field_7b0) == 0x7b0 ? 1 : -1];
typedef char check_udonge_field_7b4[offsetof(UdongeActionStateView, field_7b4) == 0x7b4 ? 1 : -1];
typedef char check_udonge_field_7b8[offsetof(UdongeActionStateView, field_7b8) == 0x7b8 ? 1 : -1];
}
