#pragma once
#include <stddef.h>

namespace th105 {
class SuikaActionStateView;
extern int g_battle_difficulty;
unsigned __cdecl suika_random(int);
unsigned __cdecl suika_random_u32();
float __cdecl suika_atan(float, float);
float __cdecl suika_square(float);
float __cdecl suika_sine_int(int);
float __cdecl suika_absolute(float);
float __cdecl suika_sine(float);
float __cdecl suika_cosine(float);
float __fastcall suika_surface(SuikaActionStateView *);
unsigned char __fastcall suika_on_surface(SuikaActionStateView *);
struct SuikaActionScratch { void reset(); void oriented_components(float, float); };

// Partial receiver; never instantiate as a recovered complete Character.
class SuikaActionStateView {
public:
    virtual void scalar_delete_slot_00();
    virtual int set_action_sequence_and_finalize(short, int);
    virtual int set_action_and_finalize(short);
    virtual int select_sequence(int);
    virtual int reset_sequence();
    virtual unsigned char next_sequence_block();
    virtual int previous_sequence_block();
    virtual int set_sequence_frame(short);
    virtual unsigned char next_sequence_frame();

    void dispatch_character_wave_handle(unsigned);
    void forward_hit_quantity(int, int, short, signed char);
    void dispatch_action_state_vslot28();
    unsigned char landing();
    int crossed();
    signed char classify_fighter_x_boundary();
    unsigned char advance();
    void zero_motion();
    void event(unsigned);
    void flip();
    unsigned char directional(int);
    void layout(float);
    void consume_steps(signed char);
    void set_counter_48a(short);
    signed char shared_first(signed char, float);
    signed char shared_second(signed char, float);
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
        reinterpret_cast<SuikaActionScratch *>(reinterpret_cast<unsigned char *>(this) + 4)->reset();
    }
    __forceinline void dash_dust(bool reverse) {
        effect(124,
            static_cast<float>(position_x + 50.0 - static_cast<float>(suika_random_u32() % 100u)),
            static_cast<float>(static_cast<float>(suika_random_u32() % 200u) + position_y),
            reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing), 1);
    }
    __forceinline void dash_effects(bool reverse, double height, bool ahead) {
        effect(125,
            ahead ? static_cast<float>(80 * facing + position_x) : position_x,
            static_cast<float>(position_y + height),
            reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing), 1);
        effect(126, position_x, static_cast<float>(position_y + height),
            reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing), 1);
        event(31);
    }
    __forceinline void decelerate(double step, bool clear) {
        velocity_x = static_cast<float>(velocity_x - step);
        if (velocity_x < 0.0f) { velocity_x = 0.0f; if (clear) landing_slide = 0; }
    }
    __forceinline void spawn_offset(int object, int xoff, double height, float *p, int count, int layer = 1) {
        spawn(object,
            xoff == 0 ? position_x : xoff < 0 ? static_cast<float>(position_x - (-xoff * facing)) : static_cast<float>(xoff * facing + position_x),
            height == 0.0 ? position_y : height < 0.0 ? static_cast<float>(position_y - (-height)) : static_cast<float>(position_y + height),
            facing, layer, p, count);
    }
    __forceinline void idle_motion() {
        if (!landing_slide) {
            zero_motion();
        } else {
            if (velocity_x > 0.0f) {
                velocity_x = static_cast<float>(velocity_x - 0.5);
                if (velocity_x < 0.0f) { zero_motion(); landing_slide = 0; }
            }
            if (velocity_x < 0.0f) {
                velocity_x = static_cast<float>(velocity_x + 0.5);
                if (velocity_x > 0.0f) { zero_motion(); landing_slide = 0; }
            }
        }
    }
    __forceinline void ground_face() {
        if (position_x > opponent->position_x) facing = -1;
        if (position_x < opponent->position_x) facing = 1;
    }
    __forceinline void aim_short(short low, short high) {
        float dx = static_cast<float>((opponent->position_x - position_x) * facing);
        work_short_2 = static_cast<short>(-static_cast<short>(static_cast<int>(suika_atan(opponent->position_y - position_y, dx))));
        if (work_short_2 < low) work_short_2 = low;
        if (work_short_2 > high) work_short_2 = high;
    }
    __forceinline void aim_float(float minimum, float maximum) {
        float dx = static_cast<float>((opponent->position_x - position_x) * facing);
        work_float_2 = -suika_atan(opponent->position_y - position_y, dx);
        if (work_float_2 < minimum) work_float_2 = minimum;
        if (work_float_2 > maximum) work_float_2 = maximum;
    }
    __forceinline void release_fragments811() {
        work_short_1 = 1; float p[3]; p[2] = 1.0f; float n = 0.0f;
        do {
            p[0] = static_cast<float>((n * 60.0 - 20.0) + static_cast<float>(suika_random(40)));
            p[1] = static_cast<float>(static_cast<float>(suika_random(8)) + 30.0);
            if (p[0] < 0.0f || p[0] > 180.0f) work_short_0 = -1; else work_short_0 = 1;
            spawn_offset(811, 40, 0.0, p, 3, static_cast<unsigned char>(work_short_0));
            n = static_cast<float>(n + 1.0);
        } while (n < 6.0f);
    }
    __forceinline void impact_fragments811() {
        float p[3] = {0.0f, 0.0f, 0.0f}; spawn_offset(811, 40, 0.0, p, 3);
        p[2] = 2.0f; spawn_offset(811, 40, 0.0, p, 3, -1); p[2] = 1.0f; float n = 0.0f;
        do {
            p[0] = static_cast<float>((n * 60.0 - 20.0) + static_cast<float>(suika_random(40)));
            p[1] = static_cast<float>(static_cast<float>(suika_random(8)) + 30.0);
            if (p[0] < 0.0f || p[0] > 180.0f) work_short_0 = -1; else work_short_0 = 1;
            spawn_offset(811, 40, 0.0, p, 3, static_cast<unsigned char>(work_short_0));
            n = static_cast<float>(n + 1.0);
        } while (n < 6.0f);
    }
    __forceinline void mist817() {
        float p[3];
        p[0] = static_cast<float>(suika_random(360));
        p[1] = static_cast<float>(static_cast<float>(suika_random(5)) + 5.0);
        p[2] = 5.0f;
        spawn(817,
            static_cast<float>(static_cast<double>(static_cast<float>(suika_random(60))) + position_x - 30.0),
            static_cast<float>(static_cast<double>(static_cast<float>(suika_random(60))) + position_y + 30.0),
            facing, 1, p, 3);
    }
    __forceinline void steer_cloud(double rate) {
        velocity_x = static_cast<float>(velocity_x + facing * (input_horizontal * rate));
        velocity_y = static_cast<float>(velocity_y - input_vertical * rate);
        if (velocity_x > 10.0f) velocity_x = 10.0f;
        if (velocity_x < -10.0f) velocity_x = -10.0f;
        if (velocity_y > 10.0f) velocity_y = 10.0f;
        if (velocity_y < -10.0f) velocity_y = -10.0f;
    }
    __forceinline void shot808_burst(bool air, bool phase) {
        if (work_short_0 > 0 && (sequence_index == 2 || sequence_index == 3)) {
            if (work_short_0 % 4 == 1) {
                if (phase) charge_card_gauge(10);
                collision_result = 1; aim_short(-10, 10); dispatch_character_wave_handle(9);
                if (!air) effect(129, position_x, position_y, facing, -1);
                if (air ? work_short_4 == 1 : work_flag_0 == 1) {
                    double base = work_short_2 + 30.0;
                    float p[3]; p[0] = static_cast<float>(base - static_cast<float>(suika_random_u32() % 60u)); p[1] = 15.0f; p[2] = static_cast<float>(suika_random(4));
                    spawn_offset(808, 44, 85.0, p, 3);
                } else {
                    double base = work_short_2 + 30.0;
                    float p[3]; p[0] = static_cast<float>(base - static_cast<float>(suika_random_u32() % 60u)); p[1] = 15.0f; p[2] = static_cast<float>(suika_random(4));
                    spawn_offset(808, 44, 85.0, p, 3);
                }
            }
            ++work_short_0;
        }
    }
    __forceinline void spell_flash(int xoff, double height, int window) {
        set_counter_48a(40); event(23);
        effect(115,
            xoff < 0 ? static_cast<float>(position_x - (-xoff * facing))
                : xoff ? static_cast<float>(xoff * facing + position_x) : position_x,
            static_cast<float>(position_y + height), facing, 1);
        sequence_window(0, window, 60); secondary_cycle();
    }
    __forceinline void sync_grab_peer() {
        opponent->position_x = static_cast<float>(facing * (velocity_x + 45.0) + position_x);
        opponent->position_y = static_cast<float>(position_y + 120.0 + velocity_y);
    }
    __forceinline void pose_grab_peer(float rotation, int xoff, double height) {
        opponent->rotation_z = rotation;
        opponent->position_x = xoff < 0 ? static_cast<float>(position_x - (-xoff * facing)) : static_cast<float>(xoff * facing + position_x);
        opponent->position_y = static_cast<float>(position_y + height);
    }
    __forceinline void ending_smoke999() {
        float p[3]; p[0] = static_cast<float>(suika_random(360));
        p[1] = static_cast<float>(static_cast<float>(static_cast<float>(suika_random(50)) * static_cast<double>(0.1f)) + 6.0);
        p[2] = 1.0f;
        spawn_offset(999, 0, 100.0, p, 3);
    }
    __forceinline void ending_fragments811() {
        float p[3]; float n = 0.0f;
        do {
            p[0] = static_cast<float>((n * 36.0 - 20.0) + static_cast<float>(suika_random(40)));
            p[1] = static_cast<float>(static_cast<float>(suika_random(8)) + 30.0);
            p[2] = 1.0f;
            if (p[0] < 0.0f || p[0] > 180.0f) work_short_0 = -1; else work_short_0 = 1;
            spawn_offset(811, 40, 0.0, p, 3, static_cast<unsigned char>(work_short_0));
            n = static_cast<float>(n + 1.0);
        } while (n < 10.0f);
    }
    __forceinline void burst999() {
        float n = 0.0f; float p[3];
        do {
            p[0] = static_cast<float>((n * 45.0 - 20.0) + static_cast<float>(suika_random(40)));
            p[1] = static_cast<float>(static_cast<float>(suika_random(13)) + 12.0);
            p[2] = 0.0f;
            spawn_offset(999, 0, 100.0, p, 3);
            n = static_cast<float>(n + 1.0);
        } while (n < 8.0f);
    }
    __forceinline void orbit_particle930() {
        float p[3]; p[0] = static_cast<float>(suika_random(360)); p[1] = static_cast<float>(suika_random(120)); p[2] = 1.0f;
        spawn(930,
            static_cast<float>(suika_cosine(-p[0]) * p[1] + position_x),
            static_cast<float>(suika_sine(-p[0]) * p[1] + position_y),
            facing, 1, p, 3);
    }
    __forceinline void shot_particle930() {
        float p[3]; p[0] = static_cast<float>(suika_random(360)); p[1] = 0.0f; p[2] = 4.0f;
        float radius = static_cast<float>(suika_random(120));
        spawn(930,
            static_cast<float>(suika_cosine(-p[0]) * radius + position_x),
            static_cast<float>(suika_sine(-p[0]) * radius + position_y),
            facing, 1, p, 3);
    }
    __forceinline void moving_grab_pose(float rotation, double xoff, double height) {
        opponent->rotation_z = rotation;
        opponent->position_x = static_cast<float>(facing * (velocity_x + xoff) + position_x);
        if (height == 0.0) opponent->position_y = static_cast<float>(velocity_y + position_y);
        else opponent->position_y = static_cast<float>((position_y + height) + velocity_y);
    }
    __forceinline void moving_grab_vertical() {
        opponent->rotation_z = 0.0f;
        double offset = velocity_x * (-30.0);
        opponent->position_x = static_cast<float>(offset * facing + position_x);
        opponent->position_y = static_cast<float>(position_y + 110.0 + velocity_y);
        opponent->set_action_and_finalize(107);
    }
    __forceinline void grab_impact_effect(int object, int xoff) {
        effect(object, static_cast<float>(xoff * facing + position_x), static_cast<float>(position_y + 10.0), facing, 1);
    }
    __forceinline void giant_ring855(float *p, float count, double spacing, float speed, int xoff) {
        float n = 0.0f;
        do {
            p[0] = static_cast<float>((n * spacing - 20.0) + static_cast<float>(suika_random(40)));
            p[1] = speed; p[2] = 2.0f;
            if (p[0] < 0.0f || p[0] > 180.0f) work_short_0 = -1; else work_short_0 = 1;
            spawn_offset(855, xoff, 0.0, p, 3, static_cast<unsigned char>(work_short_0));
            n = static_cast<float>(n + 1.0);
        } while (n < count);
    }
    __forceinline void giant_ring920(int object, float *p, float count, double spacing, float speed, int xoff) {
        float n = 0.0f;
        do {
            p[0] = static_cast<float>((n * spacing - 20.0) + static_cast<float>(suika_random(40)));
            p[1] = speed; p[2] = 2.0f;
            if (p[0] < 0.0f || p[0] > 180.0f) work_short_0 = -1; else work_short_0 = 1;
            spawn_offset(object, xoff, 0.0, p, 3, static_cast<unsigned char>(work_short_0));
            n = static_cast<float>(n + 1.0);
        } while (n < count);
    }
    __forceinline void update_oriented_velocity() {
        reinterpret_cast<SuikaActionScratch *>(reinterpret_cast<unsigned char *>(this) + 4)->oriented_components(work_float_2, work_float_1);
    }

    unsigned char unknown_004[0xe8];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char unknown_0fc[0x4];
    float acceleration_y;
    signed char facing;
    unsigned char unknown_105[0x3];
    float center_x;
    float center_y;
    unsigned char unknown_110[0x3];
    unsigned char color_alpha;
    unsigned char unknown_114[0x8];
    float scale_x;
    float scale_y;
    unsigned char unknown_124[0x8];
    float rotation_z;
    unsigned char unknown_130[0xc];
    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    unsigned char unknown_148[0x20];
    SuikaActionStateView * owner_fighter;
    unsigned char unknown_16c[0x4];
    SuikaActionStateView * opponent;
    short health;
    unsigned char unknown_176[0x6];
    unsigned char skill_index;
    unsigned char unknown_17d[0x3];
    int collision_result;
    signed char remaining_hits;
    unsigned char unknown_185;
    short hit_stop;
    unsigned char unknown_188[0x4];
    float hit_velocity_x;
    float hit_velocity_y;
    unsigned char unknown_194[0x2ea];
    signed char landing_slide;
    unsigned char byte_47f;
    unsigned char unknown_480[0x2];
    short spirit;
    unsigned char unknown_484[0x8];
    short time_stop;
    unsigned char unknown_48e[0x1a];
    short melee_invulnerable_time;
    unsigned char unknown_4aa[0x2];
    short bullet_invulnerable_time;
    short graze_time;
    unsigned char unknown_4b0[0x2];
    short weather_seal_time;
    unsigned char unknown_4b4[0x4];
    int weather;
    unsigned char unknown_4bc[0x4];
    float damage_taken_multiplier;
    unsigned char unknown_4c4[0x140];
    signed char skill_level_0;
    unsigned char unknown_605;
    signed char skill_level_2;
    unsigned char unknown_607[0x2];
    signed char skill_level_5;
    signed char skill_level_6;
    unsigned char unknown_60b[0x4a];
    unsigned char byte_655;
    unsigned char unknown_656[0x56];
    float corner_pushback;
    unsigned char unknown_6b0[0x4];
    int input_horizontal;
    int input_vertical;
    int input_a;
    int input_b;
    int input_c;
    int input_d;
    unsigned char unknown_6cc[0x10];
    unsigned int uint_6dc;
    unsigned int uint_6e0;
    unsigned int uint_6e4;
    unsigned char unknown_6e8[0xc];
    unsigned int released_a;
    unsigned int released_b;
    unsigned int released_c;
    unsigned char unknown_700[0x2c];
    unsigned char fighter_category;
    unsigned char unknown_72d[0x3];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    short work_short_3;
    short work_short_4;
    unsigned char unknown_73a[0x2];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    float work_float_3;
    unsigned char unknown_74c[0x4];
    unsigned char work_flag_0;
    unsigned char unknown_751[0x13];
    short control_word_0;
    short control_word_1;
    short control_delay;
    short control_phase;
    short control_step;
    unsigned char unknown_76e[0x32];
    short default_center_x;
    short default_center_y;
    short word_7a4;
    short word_7a6;
};

typedef char check_suika_x_ec[offsetof(SuikaActionStateView, position_x) == 0xec ? 1 : -1];
typedef char check_suika_y_f0[offsetof(SuikaActionStateView, position_y) == 0xf0 ? 1 : -1];
typedef char check_suika_velocity_x_f4[offsetof(SuikaActionStateView, velocity_x) == 0xf4 ? 1 : -1];
typedef char check_suika_velocity_y_f8[offsetof(SuikaActionStateView, velocity_y) == 0xf8 ? 1 : -1];
typedef char check_suika_acceleration_y_100[offsetof(SuikaActionStateView, acceleration_y) == 0x100 ? 1 : -1];
typedef char check_suika_facing_104[offsetof(SuikaActionStateView, facing) == 0x104 ? 1 : -1];
typedef char check_suika_field_108[offsetof(SuikaActionStateView, center_x) == 0x108 ? 1 : -1];
typedef char check_suika_field_10c[offsetof(SuikaActionStateView, center_y) == 0x10c ? 1 : -1];
typedef char check_suika_byte_113[offsetof(SuikaActionStateView, color_alpha) == 0x113 ? 1 : -1];
typedef char check_suika_scale_x_11c[offsetof(SuikaActionStateView, scale_x) == 0x11c ? 1 : -1];
typedef char check_suika_scale_y_120[offsetof(SuikaActionStateView, scale_y) == 0x120 ? 1 : -1];
typedef char check_suika_field_12c[offsetof(SuikaActionStateView, rotation_z) == 0x12c ? 1 : -1];
typedef char check_suika_action_id_13c[offsetof(SuikaActionStateView, current_action) == 0x13c ? 1 : -1];
typedef char check_suika_sequence_index_13e[offsetof(SuikaActionStateView, sequence_index) == 0x13e ? 1 : -1];
typedef char check_suika_frame_index_140[offsetof(SuikaActionStateView, frame_index) == 0x140 ? 1 : -1];
typedef char check_suika_frame_timer_142[offsetof(SuikaActionStateView, frame_timer) == 0x142 ? 1 : -1];
typedef char check_suika_time_counter_144[offsetof(SuikaActionStateView, sequence_time) == 0x144 ? 1 : -1];
typedef char check_suika_owner_168[offsetof(SuikaActionStateView, owner_fighter) == 0x168 ? 1 : -1];
typedef char check_suika_fighter_170[offsetof(SuikaActionStateView, opponent) == 0x170 ? 1 : -1];
typedef char check_suika_word_174[offsetof(SuikaActionStateView, health) == 0x174 ? 1 : -1];
typedef char check_suika_byte_17c[offsetof(SuikaActionStateView, skill_index) == 0x17c ? 1 : -1];
typedef char check_suika_field_180[offsetof(SuikaActionStateView, collision_result) == 0x180 ? 1 : -1];
typedef char check_suika_byte_184[offsetof(SuikaActionStateView, remaining_hits) == 0x184 ? 1 : -1];
typedef char check_suika_word_186[offsetof(SuikaActionStateView, hit_stop) == 0x186 ? 1 : -1];
typedef char check_suika_field_18c[offsetof(SuikaActionStateView, hit_velocity_x) == 0x18c ? 1 : -1];
typedef char check_suika_field_190[offsetof(SuikaActionStateView, hit_velocity_y) == 0x190 ? 1 : -1];
typedef char check_suika_byte_47e[offsetof(SuikaActionStateView, landing_slide) == 0x47e ? 1 : -1];
typedef char check_suika_byte_47f[offsetof(SuikaActionStateView, byte_47f) == 0x47f ? 1 : -1];
typedef char check_suika_word_482[offsetof(SuikaActionStateView, spirit) == 0x482 ? 1 : -1];
typedef char check_suika_word_48c[offsetof(SuikaActionStateView, time_stop) == 0x48c ? 1 : -1];
typedef char check_suika_word_4a8[offsetof(SuikaActionStateView, melee_invulnerable_time) == 0x4a8 ? 1 : -1];
typedef char check_suika_word_4ac[offsetof(SuikaActionStateView, bullet_invulnerable_time) == 0x4ac ? 1 : -1];
typedef char check_suika_word_4ae[offsetof(SuikaActionStateView, graze_time) == 0x4ae ? 1 : -1];
typedef char check_suika_word_4b2[offsetof(SuikaActionStateView, weather_seal_time) == 0x4b2 ? 1 : -1];
typedef char check_suika_field_4b8[offsetof(SuikaActionStateView, weather) == 0x4b8 ? 1 : -1];
typedef char check_suika_field_4c0[offsetof(SuikaActionStateView, damage_taken_multiplier) == 0x4c0 ? 1 : -1];
typedef char check_suika_byte_604[offsetof(SuikaActionStateView, skill_level_0) == 0x604 ? 1 : -1];
typedef char check_suika_byte_606[offsetof(SuikaActionStateView, skill_level_2) == 0x606 ? 1 : -1];
typedef char check_suika_byte_609[offsetof(SuikaActionStateView, skill_level_5) == 0x609 ? 1 : -1];
typedef char check_suika_byte_60a[offsetof(SuikaActionStateView, skill_level_6) == 0x60a ? 1 : -1];
typedef char check_suika_byte_655[offsetof(SuikaActionStateView, byte_655) == 0x655 ? 1 : -1];
typedef char check_suika_field_6ac[offsetof(SuikaActionStateView, corner_pushback) == 0x6ac ? 1 : -1];
typedef char check_suika_field_6b4[offsetof(SuikaActionStateView, input_horizontal) == 0x6b4 ? 1 : -1];
typedef char check_suika_field_6b8[offsetof(SuikaActionStateView, input_vertical) == 0x6b8 ? 1 : -1];
typedef char check_suika_field_6bc[offsetof(SuikaActionStateView, input_a) == 0x6bc ? 1 : -1];
typedef char check_suika_field_6c0[offsetof(SuikaActionStateView, input_b) == 0x6c0 ? 1 : -1];
typedef char check_suika_field_6c4[offsetof(SuikaActionStateView, input_c) == 0x6c4 ? 1 : -1];
typedef char check_suika_field_6c8[offsetof(SuikaActionStateView, input_d) == 0x6c8 ? 1 : -1];
typedef char check_suika_uint_6dc[offsetof(SuikaActionStateView, uint_6dc) == 0x6dc ? 1 : -1];
typedef char check_suika_uint_6e0[offsetof(SuikaActionStateView, uint_6e0) == 0x6e0 ? 1 : -1];
typedef char check_suika_uint_6e4[offsetof(SuikaActionStateView, uint_6e4) == 0x6e4 ? 1 : -1];
typedef char check_suika_uint_6f4[offsetof(SuikaActionStateView, released_a) == 0x6f4 ? 1 : -1];
typedef char check_suika_uint_6f8[offsetof(SuikaActionStateView, released_b) == 0x6f8 ? 1 : -1];
typedef char check_suika_uint_6fc[offsetof(SuikaActionStateView, released_c) == 0x6fc ? 1 : -1];
typedef char check_suika_byte_72c[offsetof(SuikaActionStateView, fighter_category) == 0x72c ? 1 : -1];
typedef char check_suika_word_730[offsetof(SuikaActionStateView, work_short_0) == 0x730 ? 1 : -1];
typedef char check_suika_word_732[offsetof(SuikaActionStateView, work_short_1) == 0x732 ? 1 : -1];
typedef char check_suika_word_734[offsetof(SuikaActionStateView, work_short_2) == 0x734 ? 1 : -1];
typedef char check_suika_word_736[offsetof(SuikaActionStateView, work_short_3) == 0x736 ? 1 : -1];
typedef char check_suika_word_738[offsetof(SuikaActionStateView, work_short_4) == 0x738 ? 1 : -1];
typedef char check_suika_field_73c[offsetof(SuikaActionStateView, work_float_0) == 0x73c ? 1 : -1];
typedef char check_suika_field_740[offsetof(SuikaActionStateView, work_float_1) == 0x740 ? 1 : -1];
typedef char check_suika_field_744[offsetof(SuikaActionStateView, work_float_2) == 0x744 ? 1 : -1];
typedef char check_suika_field_748[offsetof(SuikaActionStateView, work_float_3) == 0x748 ? 1 : -1];
typedef char check_suika_byte_750[offsetof(SuikaActionStateView, work_flag_0) == 0x750 ? 1 : -1];
typedef char check_suika_word_764[offsetof(SuikaActionStateView, control_word_0) == 0x764 ? 1 : -1];
typedef char check_suika_word_766[offsetof(SuikaActionStateView, control_word_1) == 0x766 ? 1 : -1];
typedef char check_suika_word_768[offsetof(SuikaActionStateView, control_delay) == 0x768 ? 1 : -1];
typedef char check_suika_word_76a[offsetof(SuikaActionStateView, control_phase) == 0x76a ? 1 : -1];
typedef char check_suika_word_76c[offsetof(SuikaActionStateView, control_step) == 0x76c ? 1 : -1];
typedef char check_suika_word_7a0[offsetof(SuikaActionStateView, default_center_x) == 0x7a0 ? 1 : -1];
typedef char check_suika_word_7a2[offsetof(SuikaActionStateView, default_center_y) == 0x7a2 ? 1 : -1];
typedef char check_suika_word_7a4[offsetof(SuikaActionStateView, word_7a4) == 0x7a4 ? 1 : -1];
typedef char check_suika_word_7a6[offsetof(SuikaActionStateView, word_7a6) == 0x7a6 ? 1 : -1];
}
