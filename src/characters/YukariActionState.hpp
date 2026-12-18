#pragma once
#include <stddef.h>
#include <deque>
#include "battle/SpellRuntime.hpp"

namespace th105 {
class YukariActionStateView;
extern int g_battle_difficulty;
unsigned __cdecl yukari_random(int);
unsigned __cdecl yukari_random_u32();
float __cdecl yukari_atan(float, float);
float __cdecl sqrt_float_value(float);
float __cdecl absolute_scalar_float(float);
float __cdecl yukari_sine(float);
float __cdecl yukari_cosine(float);
float __fastcall yukari_surface(YukariActionStateView *);
unsigned char __fastcall yukari_on_surface(YukariActionStateView *);
struct YukariActionScratch { void reset(); };

// Partial receiver; never instantiate as a recovered complete Fighter.
class YukariActionStateView {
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

    unsigned char pad_004[0xe8];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char pad_0fc[0x4];
    float acceleration_y;
    signed char facing;
    unsigned char pad_105[0x3];
    float center_x;
    float center_y;
    unsigned char pad_110[0x3];
    unsigned char color_alpha;
    unsigned char pad_114[0x8];
    float scale_x;
    unsigned char pad_120[0xc];
    float rotation_z;
    unsigned char pad_130[0xc];
    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    unsigned char pad_148[0x20];
    YukariActionStateView *owner_fighter;
    unsigned char pad_16c[0x4];
    YukariActionStateView *opponent;
    unsigned char pad_174[0x8];
    unsigned char skill_index;
    unsigned char pad_17d[0x3];
    int collision_result;
    unsigned char remaining_hits;
    unsigned char pad_185[0x1];
    short hit_stop;
    unsigned char pad_188[0x2f6];
    unsigned char landing_slide;
    unsigned char byte_47f;
    unsigned char pad_480[0x2];
    short spirit;
    unsigned char pad_484[0x6];
    short pending_time_stop;
    short time_stop;
    unsigned char pad_48e[0x2];
    unsigned char hit_by_melee;
    unsigned char pad_491[0x17];
    short melee_invulnerable_time;
    unsigned char pad_4aa[0x2];
    short bullet_invulnerable_time;
    short graze_time;
    unsigned char pad_4b0[0x8];
    int weather;
    unsigned char pad_4bc[0x9e];
    signed char hand_count;
    unsigned char pad_55b[0x1];
    std::deque<FighterSequenceSlot> cards_55c;
    unsigned char pad_570[0x95];
    signed char skill_level_1;
    unsigned char pad_606[0x3];
    signed char skill_level_5;
    unsigned char pad_60a[0x4b];
    unsigned char byte_655;
    unsigned char pad_656[0x56];
    float corner_pushback;
    unsigned char pad_6b0[0x4];
    int input_horizontal;
    int input_vertical;
    int input_a;
    int input_b;
    int input_c;
    int input_d;
    unsigned char pad_6cc[0x60];
    unsigned char fighter_category;
    unsigned char pad_72d[0x3];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    short work_short_3;
    short work_short_4;
    unsigned char pad_73a[0x2];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    unsigned char pad_748[0x8];
    unsigned char work_flag_0;
    unsigned char work_flag_1;
    unsigned char pad_752[0x12];
    short control_word_0;
    short control_word_1;
    short control_delay;
    short control_phase;
    short control_step;
    unsigned char pad_76e[0x32];
    short default_center_x;
    short default_center_y;
    short word_7a4;
    unsigned char pad_7a6[0x16];
    short word_7bc;
    short word_7be;
    short word_7c0;
    unsigned char pad_7c2[0x2];
    short word_7c4;
    short word_7c6;

    __forceinline bool entry(short seq) {
        return !sequence_time && !frame_timer && !frame_index && sequence_index == seq;
    }
    __forceinline void reset_action_scratch() {
        reinterpret_cast<YukariActionScratch *>(reinterpret_cast<unsigned char *>(this) + 4)->reset();
    }
    __forceinline void dash_dust(bool reverse) {
        double base = position_x + 50.0;
        if (reverse) {
            effect(124, static_cast<float>(base - static_cast<float>(yukari_random_u32() % 100u)),
                   static_cast<float>(static_cast<float>(yukari_random_u32() % 200u) + position_y),
                   static_cast<unsigned char>(-facing), 1);
        } else {
            effect(124, static_cast<float>(base - static_cast<float>(yukari_random_u32() % 100u)),
                   static_cast<float>(static_cast<float>(yukari_random_u32() % 200u) + position_y),
                   static_cast<unsigned char>(facing), 1);
        }
    }
    __forceinline void dash_effects(bool reverse, double height, bool ahead) {
        if (reverse) {
            effect(125, ahead ? static_cast<float>(80 * static_cast<signed char>(-facing) + static_cast<double>(position_x)) : position_x,
                   static_cast<float>(position_y + height), static_cast<unsigned char>(-facing), 1);
            effect(126, position_x, static_cast<float>(position_y + height), static_cast<unsigned char>(-facing), 1);
        } else {
            effect(125, ahead ? static_cast<float>(80 * facing + static_cast<double>(position_x)) : position_x,
                   static_cast<float>(position_y + height), static_cast<unsigned char>(facing), 1);
            effect(126, position_x, static_cast<float>(position_y + height), static_cast<unsigned char>(facing), 1);
        }
        event(31);
    }
    __forceinline void idle_motion() {
        if (!landing_slide) { zero_motion(); return; }
        if (velocity_x > 0.0f) {
            velocity_x = static_cast<float>(velocity_x - 0.5);
            if (velocity_x < 0.0f) { zero_motion(); landing_slide = 0; }
        }
        if (velocity_x < 0.0f) {
            velocity_x = static_cast<float>(velocity_x + 0.5);
            if (velocity_x > 0.0f) { zero_motion(); landing_slide = 0; }
        }
    }
    __forceinline void ground_face() {
        if (position_x > opponent->position_x) facing = -1;
        if (position_x < opponent->position_x) facing = 1;
    }
    __forceinline void normal_jump(float vx) {
        if (!sequence_index) {
            landing();
            if (!sequence_index && !landing_slide) zero_motion();
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(crossed())) {
                set_action_and_finalize(10); position_y = yukari_surface(this); zero_motion(); return;
            }
        }
        advance();
        if (entry(1)) { velocity_x = vx; velocity_y = 12.5f; acceleration_y = 0.55f; landing_slide = 0; }
    }
    __forceinline void spawn_offset(int object, int xoff, double height, float *p, int count) {
        spawn(object,
            xoff == 0 ? position_x : static_cast<float>(xoff * facing + static_cast<double>(position_x)),
            static_cast<float>(position_y + height), facing, 1, p, count);
    }
    __forceinline void ensure_recovery_object() {
        if (!word_7a4) { word_7a4 = 1; spawn(999, position_x, position_y, facing, -1, 0, 0); }
    }
    __forceinline void recovery_land(short action) {
        work_short_0 = static_cast<short>(100 * static_cast<int>(velocity_x));
        work_short_1 = static_cast<short>(100 * static_cast<int>(velocity_y));
        zero_motion(); position_y = yukari_surface(this); set_action_and_finalize(action);
    }
    __forceinline void recovery_slide(double step, bool counter_velocity) {
        if (classify_fighter_x_boundary() && velocity_x < 0.0f) {
            velocity_x = static_cast<float>(velocity_x + step);
            if (velocity_x > 0.0f) velocity_x = 0.0f;
            if (hit_by_melee) corner_pushback = counter_velocity ? static_cast<float>(work_short_0 * -2.0) : velocity_x;
        }
    }
    __forceinline bool recovery_entry_sequence() {
        if (entry(1)) { ensure_recovery_object(); if (velocity_y != 0.0f) { if (velocity_x == 0.0f) select_sequence(3); else select_sequence(2); return true; } }
        return false;
    }
    __forceinline void packet981(float mode) {
        float p[3] = {0.0f, 0.0f, mode}; spawn(981, position_x, position_y, facing, -1, p, 3);
    }
    __forceinline void packet981_pair() {
        float p[3] = {0.0f, 0.0f, 0.0f}; spawn(981, position_x, position_y, facing, -1, p, 3);
        p[2] = 6.0f; spawn(981, position_x, position_y, facing, -1, p, 3);
    }
    __forceinline bool recover_action() {
        if (!advance()) return false;
        if (fighter_category == 2) { set_action_and_finalize(700); melee_invulnerable_time = 3; bullet_invulnerable_time = 3; return true; }
        set_action_and_finalize(0); if (input_vertical > 0) set_action_and_finalize(1); return false;
    }
    __forceinline void decelerate(double amount, bool clear) {
        velocity_x = static_cast<float>(velocity_x - amount);
        if (velocity_x < 0.0f) { velocity_x = 0.0f; if (clear) landing_slide = 0; }
    }
    __forceinline void packet848(float mode, int layer) {
        float p[3] = {0.0f, 0.0f, mode}; spawn(848, position_x, position_y, facing, layer, p, 3);
    }
    __forceinline void aim800(float cap) {
        work_float_2 = -yukari_atan(opponent->position_y - position_y, static_cast<float>((opponent->position_x - position_x) * static_cast<double>(facing)));
        if (work_float_2 < -cap) work_float_2 = -cap;
        if (work_float_2 > cap) work_float_2 = cap;
    }
    __forceinline void charge800() {
        next_sequence_block();
        effect(62, static_cast<float>(30 * facing + static_cast<double>(position_x)), static_cast<float>(position_y + 190.0), static_cast<unsigned char>(facing), 1);
    }
    __forceinline void fan800(double height, bool air) {
        if (work_short_0 != 1) return;
        if (!sequence_index) {
            if (work_short_1 % 3 == 0 && work_short_2 < 5) {
                collision_result = 1; if (air && !work_short_2) counter(200, 45);
                float p[3]; for (int n = 0; n < 45; n += 15) { p[0] = static_cast<float>((work_float_2 - 20.0) + 10 * work_short_2 + n - 15.0); p[1] = 10.0f; p[2] = 0.0f; spawn_offset(800, 82, height, p, 3); }
                charge_card_gauge(10); dispatch_character_wave_handle(2); ++work_short_2;
            }
        } else {
            if (work_short_1 % 3 == (air ? 1 : 0) && work_short_2 < 5) {
                collision_result = 1; if (air && !work_short_2) counter(200, 45);
                float p[3]; for (int n = 0; n < 75; n += 15) { p[0] = static_cast<float>((work_float_2 - 20.0) + 10 * work_short_2 + n - 30.0); p[1] = 10.0f; p[2] = 0.0f; spawn_offset(800, 82, height, p, 3); }
                charge_card_gauge(10); dispatch_character_wave_handle(2); ++work_short_2;
            }
        }
        ++work_short_1;
    }
    __forceinline void ground800() {
        landing(); if (!input_b) work_flag_0 = 0; fan800(135.0, false);
        if (advance()) set_action_and_finalize(0); if (entry(1)) { set_action_and_finalize(0); return; }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 2 && work_flag_0) { charge800(); return; }
            if (!frame_timer && frame_index == 3) {
                work_short_0 = 1;
                work_float_2 = -yukari_atan(opponent->position_y - position_y, static_cast<float>((opponent->position_x - position_x) * static_cast<double>(facing)));
                counter(200, 45);
                if (work_float_2 < -30.0f) work_float_2 = -30.0f; if (work_float_2 > 30.0f) work_float_2 = 30.0f;
            }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) { work_short_0 = 1; counter(200, 45); aim800(30.0f); }
    }
    __forceinline void fan801(int x, double y, float angle) {
        float p[4];
        for (float n = 0.0f; n < 2.0f; n = static_cast<float>(n + 1.0)) { p[0] = angle; p[1] = 10.0f; p[2] = 0.0f; p[3] = static_cast<float>(5.0 + n * 5.0); spawn_offset(801, x, y, p, 4); }
        for (float n = 0.0f; n < 2.0f; n = static_cast<float>(n + 1.0)) { p[0] = angle; p[1] = -10.0f; p[2] = 0.0f; p[3] = static_cast<float>(n * 5.0 + 5.0); spawn_offset(801, x, y, p, 4); }
        p[0] = angle; p[1] = 0.0f; p[2] = 0.0f; p[3] = 0.0f; spawn_offset(801, x, y, p, 4);
    }
    __forceinline void split801(int x, double y) {
        float p[4];
        for (float n = 0.0f; n < 3.0f; n = static_cast<float>(n + 1.0)) { p[0] = -90.0f; p[1] = 10.0f; p[2] = 5.0f; p[3] = static_cast<float>(n * 5.0 + 10.0); spawn_offset(801, x, y, p, 4); }
        for (float n = 0.0f; n < 3.0f; n = static_cast<float>(n + 1.0)) { p[0] = 90.0f; p[1] = 10.0f; p[2] = 6.0f; p[3] = static_cast<float>(n * 5.0 + 10.0); spawn_offset(801, x, y, p, 4); }
    }
    __forceinline void ground810(int &control, int frame, int x) {
        landing(); skill_index = 0; if (!control) work_flag_0 = 0;
        if (advance()) set_action_and_finalize(0); if (entry(1)) { set_action_and_finalize(0); return; }
        if (!sequence_index && !frame_timer && frame_index == frame) { collision_result = 1; counter(200, 120); charge_card_gauge(50); float p[3] = {0.0f, 0.0f, 0.0f}; spawn(810, static_cast<float>(x * facing + static_cast<double>(position_x)), 0.0f, facing, 1, p, 3); dispatch_character_wave_handle(10); }
    }
    __forceinline void air810(int &control, int x) {
        if (sequence_index == 2) landing(); skill_index = 0; if (!control) work_flag_0 = 0;
        if (advance()) set_action_and_finalize(0); if (entry(1) || entry(2)) { set_action_and_finalize(9); return; }
        if (!sequence_index) { if (!frame_timer && frame_index == 4) { collision_result = 1; counter(200, 120); charge_card_gauge(50); float p[3] = {0.0f, 0.0f, 0.0f}; spawn(810, static_cast<float>(x * facing + static_cast<double>(position_x)), 640.0f, facing, 1, p, 3); dispatch_character_wave_handle(10); } if (!frame_timer && frame_index == 7) acceleration_y = 0.5f; }
    }
    __forceinline void ground811(int &control) {
        landing(); skill_index = 4; if (!control) work_flag_0 = 0;
        if (advance()) set_action_and_finalize(0); if (entry(1)) { set_action_and_finalize(0); return; }
        if (!sequence_index && !frame_timer && frame_index == 5) { counter(200, 120); charge_card_gauge(50); float p[3] = {0.0f, 0.0f, 0.0f}; spawn_offset(811, 100, 145.0, p, 3); dispatch_character_wave_handle(17); }
    }
    __forceinline void ground812(int &control, int x, double y) {
        landing(); skill_index = 8; if (!control) work_flag_0 = 0;
        if (advance()) set_action_and_finalize(0); if (entry(1)) { set_action_and_finalize(0); return; }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 4 && work_flag_0) { next_sequence_block(); effect(62, static_cast<float>(position_x - 40 * facing), static_cast<float>(position_y + 158.0), static_cast<unsigned char>(facing), 1); return; }
            if (!frame_timer && frame_index == 5) { counter(200, 120); charge_card_gauge(50); float p[3] = {0.0f, 0.0f, 0.0f}; spawn_offset(812, x, y, p, 3); dispatch_character_wave_handle(21); }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) { counter(200, 120); charge_card_gauge(50); float p[3] = {0.0f, 0.0f, 4.0f}; spawn_offset(812, x, y, p, 3); dispatch_character_wave_handle(21); }
    }
    __forceinline void air802(float speed, float first_x, float first_square, float second_x, float second_square) {
        if (sequence_index == 5) landing(); skill_index = 1;
        if (sequence_index < 5) {
            if (sequence_index == 4) { acceleration_y = 0.6f; velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f)); }
            double y = position_y + static_cast<double>(velocity_y);
            if (yukari_surface(this) >= y && velocity_y < 0.0f) { zero_motion(); position_y = yukari_surface(this); select_sequence(5); return; }
        }
        if (sequence_index == 3 && !sequence_time) {
            counter(200, 120); collision_result = 1; charge_card_gauge(50); float p[3] = {0.0f, speed, 0.0f}; spawn_offset(802, 43, 107.0, p, 3);
            p[0] = yukari_atan(135.0f, first_x); float first_speed = static_cast<float>(sqrt_float_value(first_square) / 15.0); p[1] = first_speed; p[2] = 2.0f; spawn_offset(802, 43, 107.0, p, 3);
            p[0] = yukari_atan(-135.0f, first_x); p[1] = first_speed; spawn_offset(802, 43, 107.0, p, 3);
            p[0] = yukari_atan(-115.0f, second_x); float second_speed = static_cast<float>(sqrt_float_value(second_square) / 15.0); p[1] = second_speed; spawn_offset(802, 43, 107.0, p, 3);
            p[0] = yukari_atan(115.0f, second_x); p[1] = second_speed; spawn_offset(802, 43, 107.0, p, 3);
        }
        if (advance()) set_action_and_finalize(0); if (entry(5)) { set_action_and_finalize(9); return; } if (sequence_index == 1 && sequence_time > 0) next_sequence_block();
    }
    __forceinline void hold816(int &control, float angle) {
        landing(); skill_index = 5; if (!control) work_flag_0 = 0;
        if (sequence_index == 1) { rotation_z = static_cast<float>(rotation_z - 40.0); if ((work_short_0 >= 15 && !work_flag_0) || work_short_0 >= 120) { next_sequence_block(); rotation_z = 0.0f; return; } ++work_short_0; }
        if (advance()) set_action_and_finalize(0);
        if (entry(1) && !work_short_0) { counter(200, 120); charge_card_gauge(50); float p[3] = {angle, 15.0f, 0.0f}; if (skill_level_5 >= 4) p[2] = 2.0f; spawn_offset(816, 0, 135.0, p, 3); center_x = 0.0f; center_y = 135.0f; dispatch_character_wave_handle(12); }
        if (sequence_index == 2 && !frame_timer && frame_index == 8) { dispatch_character_wave_handle(18); collision_result = 1; }
    }
    __forceinline void projectile820(bool air, float mode, int wave) {
        if (!air || sequence_index == 1) landing(); skill_index = 2;
        if (air && !sequence_index) { velocity_y -= acceleration_y; if (static_cast<unsigned char>(crossed())) { position_y = yukari_surface(this); next_sequence_block(); zero_motion(); return; } }
        if (advance()) set_action_and_finalize(0); if (air && entry(1)) { set_action_and_finalize(9); return; }
        if (!air || !sequence_index) { if (!frame_timer && frame_index == 7) { collision_result = 1; counter(200, 120); charge_card_gauge(25); float p[3] = {0.0f, 0.0f, mode}; spawn_offset(820, 65, 100.0, p, 3); dispatch_character_wave_handle(wave); } if (air && !frame_timer && frame_index == 14) acceleration_y = 0.5f; }
    }
    __forceinline void projectile821(bool air) {
        if (!air || sequence_index == 1) landing(); skill_index = 6;
        if (air && !sequence_index) { velocity_y -= acceleration_y; if (static_cast<unsigned char>(crossed())) { position_y = yukari_surface(this); next_sequence_block(); zero_motion(); return; } }
        if (advance()) set_action_and_finalize(0); if (air && entry(1)) { set_action_and_finalize(9); return; }
        if (!air || !sequence_index) { if (!frame_timer && frame_index == 7) { collision_result = 1; counter(200, 120); charge_card_gauge(50); ++word_7bc; float p[3] = {0.0f, static_cast<float>(word_7bc), 0.0f}; spawn_offset(821, 65, 100.0, p, 3); dispatch_character_wave_handle(19); } if (air && !frame_timer && frame_index == 14) acceleration_y = 0.5f; }
    }
    __forceinline void vanish825() {
        center_x = 0.0f; center_y = 100.0f; scale_x = static_cast<float>(scale_x * static_cast<double>(0.8f));
    }
    __forceinline void opening825() {
        dispatch_character_wave_handle(15); float p[3] = {0.0f, 0.0f, 0.0f}; spawn(825, position_x, static_cast<float>(position_y + 100.0), facing, -1, p, 3);
    }
    __forceinline void ground825() {
        if (sequence_index > 0) landing(); skill_index = 3;
        if (!sequence_index) { if (frame_index >= 5) vanish825(); } else decelerate(static_cast<double>(0.3f), false);
        if (sequence_index == 1 && sequence_time >= 36) next_sequence_block(); if (advance()) set_action_and_finalize(0);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 2) opening825();
            {
                if (!frame_timer && frame_index == 5) { counter(200, 120); charge_card_gauge(50); }
                if (!frame_timer && frame_index == 7) {
                    if (facing * input_horizontal > 0) position_x = static_cast<float>(450 * facing + static_cast<double>(position_x));
                    if (facing * input_horizontal < 0) position_x = static_cast<float>(position_x - 300 * facing);
                    if (!input_horizontal) position_x = static_cast<float>(250 * facing + static_cast<double>(position_x));
                    if (position_x > 980.0f && facing == 1) position_x = 980.0f;
                    if (position_x < 200.0f && facing == -1) position_x = 200.0f;
                    position_y = yukari_surface(this);
                }
            }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 3 && work_short_0 == 1) { remaining_hits = 1; ++work_short_0; }
        if (entry(1)) { if (!work_short_0) { dispatch_character_wave_handle(16); float p[3] = {0.0f, 0.0f, 1.0f}; spawn(825, static_cast<float>(70 * facing + static_cast<double>(position_x)), static_cast<float>(position_y + 100.0), facing, -1, p, 3); sequence_time = 0; scale_x = 1.0f; velocity_x = 20.0f; melee_invulnerable_time = 6; bullet_invulnerable_time = 6; } ++work_short_0; }
    }
    __forceinline void diving825() {
        if (sequence_index == 2) landing(); skill_index = 3; if (!sequence_index && frame_index >= 5) vanish825();
        if (sequence_index == 1) { center_x = 0.0f; center_y = 100.0f; rotation_z = static_cast<float>(rotation_z - 35.0); if (static_cast<unsigned char>(crossed())) { rotation_z = 0.0f; position_y = yukari_surface(this); velocity_y = 0.0f; next_sequence_block(); } }
        if (sequence_index == 2 && velocity_x != 0.0f) { velocity_x = static_cast<float>(velocity_x * static_cast<double>(0.8f)); if (absolute_scalar_float(velocity_x) < 0.01f) velocity_x = 0.0f; }
        if (advance()) set_action_and_finalize(0);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 2) opening825();
            {
                if (!frame_timer && frame_index == 5) { counter(200, 120); charge_card_gauge(50); }
                if (!frame_timer && frame_index == 7) { int input = input_horizontal * facing; if (input > 0) work_float_1 = 1.0f; else if (input < 0) work_float_1 = -1.0f; position_y = static_cast<float>(yukari_surface(this) + 600.0); }
            }
        }
        if (sequence_index == 1 && sequence_time == 6) { remaining_hits = 1; ++work_short_0; }
        if (entry(1)) { if (!work_short_0) { dispatch_character_wave_handle(16); float p[3] = {0.0f, 0.0f, 2.0f}; spawn(825, position_x, position_y, facing, -1, p, 3); sequence_time = 0; scale_x = 1.0f; velocity_x = 0.0f; velocity_y = -25.0f; velocity_x = static_cast<float>(work_float_1 * 25.0); melee_invulnerable_time = 6; bullet_invulnerable_time = 6; } ++work_short_0; }
    }
    __forceinline void opening826() {
        center_x = 0.0f; center_y = 135.0f; float p[3] = {0.0f, 0.0f, 1.0f}; spawn(826, position_x, position_y, facing, -1, p, 3);
        p[1] = 0.5f; p[2] = 4.0f; spawn(826, position_x, position_y, facing, -1, p, 3);
        p[2] = 4.0f; p[1] = 0.25f; spawn(826, position_x, position_y, facing, -1, p, 3); dispatch_character_wave_handle(1); counter(200, 120); charge_card_gauge(50);
    }
    __forceinline void packet826(float mode) {
        float p[3] = {0.0f, 0.0f, mode}; spawn(826, position_x, position_y, facing, 1, p, 3);
    }
    __forceinline void launch826(float mode) {
        velocity_x = 6.0f; float p[3] = {0.0f, 0.5f, 4.0f}; spawn(826, position_x, position_y, facing, -1, p, 3);
        p[2] = 4.0f; p[1] = 0.25f; spawn(826, position_x, position_y, facing, -1, p, 3);
        p[2] = mode; spawn(826, position_x, static_cast<float>(position_y - 250.0), facing, 1, p, 3); dispatch_character_wave_handle(1);
    }
    __forceinline void interval_clear() {
        if (collision_result && ++work_short_0 >= 6) { collision_result = 0; work_short_0 = 0; }
    }
    __forceinline void falling826() {
        velocity_y -= acceleration_y; if (sequence_time % 12 == 0) event(29); rotation_z = static_cast<float>(rotation_z - 40.0); interval_clear();
        if (static_cast<unsigned char>(crossed())) { reset_action_scratch(); position_y = yukari_surface(this); zero_motion(); next_sequence_block(); }
    }
    __forceinline void spell_flash(int xoff, double height, int outcome) {
        pending_time_stop = 40; event(23);
        effect(115,
            xoff == 0 ? position_x : xoff < 0 ? static_cast<float>(position_x - (-xoff * facing)) : static_cast<float>(xoff * facing + static_cast<double>(position_x)),
            static_cast<float>(position_y + height), static_cast<unsigned char>(facing), 1);
        sequence_window(0, outcome, 60); secondary_cycle();
    }
    __forceinline void simple_spell(int object, int flash_frame, int flash_x, double flash_y, int window, int shot_frame, int shot_x, double shot_y, int wave) {
        landing(); texture(2, 2); if (advance()) set_action_and_finalize(0);
        if (!sequence_index) {
            if (!frame_timer && frame_index == flash_frame) spell_flash(flash_x, flash_y, window);
            if (!frame_timer && frame_index == shot_frame) { float p[3] = {0.0f, 0.0f, 0.0f}; spawn_offset(object, shot_x, shot_y, p, 3); dispatch_character_wave_handle(wave); }
        }
    }
    __forceinline void shower856() {
        short tick = work_short_0; if (tick <= 0) return;
        if (tick % 2 == 0 && tick <= 60) {
            dispatch_character_wave_handle(21); float p[3] = {0.0f, work_float_0, 0.0f};
            double base_y = position_y + 350.0;
            spawn(856,
                static_cast<float>((100.0 - static_cast<double>(static_cast<float>(yukari_random(300)))) * facing + position_x),
                static_cast<float>(base_y - static_cast<double>(static_cast<float>(yukari_random(400)))),
                facing, -1, p, 3);
            work_float_0 = static_cast<float>(work_float_0 + 1.0);
        }
        ++work_short_0;
    }
    __forceinline void difficulty900(int period, int extra_modulus) {
        if (work_short_1 % period) return; dispatch_character_wave_handle(2); float p[3]; p[1] = 0.0f; p[2] = 0.0f;
        for (float n = 0.0f; n < 12.0f; n = static_cast<float>(n + 1.0)) { p[0] = static_cast<float>(n * 30.0); if (work_short_2 % 2 == 0) spawn(900, position_x, static_cast<float>(100.0 + position_y), facing, 1, p, 3); else spawn(900, position_x, static_cast<float>(100.0 + position_y), static_cast<signed char>(-facing), 1, p, 3); }
        if (extra_modulus && work_short_2 % extra_modulus == 0) { p[2] = 1.0f; for (float n = 0.0f; n < 12.0f; n = static_cast<float>(n + 1.0)) { p[0] = static_cast<float>(n * 30.0); if (work_short_2 % 4 == 0) spawn(900, position_x, static_cast<float>(position_y + 100.0), facing, 1, p, 3); else spawn(900, position_x, static_cast<float>(position_y + 100.0), static_cast<signed char>(-facing), 1, p, 3); } }
        ++work_short_2;
    }
    __forceinline void opening910() {
        center_x = 0.0f; center_y = 135.0f; float p[3] = {0.0f, 0.0f, 1.0f}; spawn(910, position_x, position_y, facing, -1, p, 3);
        p[1] = 0.5f; p[2] = 4.0f; spawn(910, position_x, position_y, facing, -1, p, 3);
        p[2] = 4.0f; p[1] = 0.25f; spawn(910, position_x, position_y, facing, -1, p, 3); dispatch_character_wave_handle(1);
    }
    __forceinline void packet910(float mode) {
        float p[3] = {0.0f, 0.0f, mode}; spawn(910, position_x, position_y, facing, 1, p, 3);
    }
    __forceinline void launch910(float mode, float vx = 6.0f) {
        velocity_x = vx; float p[3] = {0.0f, 0.5f, 4.0f}; spawn(910, position_x, position_y, facing, -1, p, 3);
        p[2] = 4.0f; p[1] = 0.25f; spawn(910, position_x, position_y, facing, -1, p, 3);
        p[2] = mode; spawn(910, position_x, static_cast<float>(position_y - 250.0), facing, 1, p, 3); dispatch_character_wave_handle(1);
    }
    __forceinline void burst910(float *p, int count, double angle, int range, int speed_range, double speed) {
        work_short_4 = 1;
        for (int i = 0; i < count; ++i) {
            p[0] = static_cast<float>(angle - static_cast<float>(yukari_random(range)));
            p[1] = static_cast<float>(static_cast<float>(yukari_random(speed_range)) * static_cast<double>(0.1f) + speed);
            p[2] = 12.0f;
            double base = position_x + 100.0;
            spawn(910, static_cast<float>(base - static_cast<float>(yukari_random(200))), owner_fighter->position_y, facing, 1, p, 3);
        }
    }
    __forceinline void finish_story_state() {
        byte_655 = 1; finalize(-1); texture(2, -1); copy_health();
        control_step = 0; control_phase = 1; control_word_1 = 0; control_delay = 0; control_word_0 = 0; event(23);
    }
};

#define TH105_YUKARI_CHECK(field, off) typedef char yukari_check_##field[offsetof(YukariActionStateView, field) == (off) ? 1 : -1]
TH105_YUKARI_CHECK(position_x, 0x0ec);
TH105_YUKARI_CHECK(position_y, 0x0f0);
TH105_YUKARI_CHECK(velocity_x, 0x0f4);
TH105_YUKARI_CHECK(velocity_y, 0x0f8);
TH105_YUKARI_CHECK(acceleration_y, 0x100);
TH105_YUKARI_CHECK(facing, 0x104);
TH105_YUKARI_CHECK(center_x, 0x108);
TH105_YUKARI_CHECK(center_y, 0x10c);
TH105_YUKARI_CHECK(color_alpha, 0x113);
TH105_YUKARI_CHECK(scale_x, 0x11c);
TH105_YUKARI_CHECK(rotation_z, 0x12c);
TH105_YUKARI_CHECK(current_action, 0x13c);
TH105_YUKARI_CHECK(sequence_index, 0x13e);
TH105_YUKARI_CHECK(frame_index, 0x140);
TH105_YUKARI_CHECK(frame_timer, 0x142);
TH105_YUKARI_CHECK(sequence_time, 0x144);
TH105_YUKARI_CHECK(owner_fighter, 0x168);
TH105_YUKARI_CHECK(opponent, 0x170);
TH105_YUKARI_CHECK(skill_index, 0x17c);
TH105_YUKARI_CHECK(collision_result, 0x180);
TH105_YUKARI_CHECK(remaining_hits, 0x184);
TH105_YUKARI_CHECK(hit_stop, 0x186);
TH105_YUKARI_CHECK(landing_slide, 0x47e);
TH105_YUKARI_CHECK(byte_47f, 0x47f);
TH105_YUKARI_CHECK(spirit, 0x482);
TH105_YUKARI_CHECK(pending_time_stop, 0x48a);
TH105_YUKARI_CHECK(time_stop, 0x48c);
TH105_YUKARI_CHECK(hit_by_melee, 0x490);
TH105_YUKARI_CHECK(melee_invulnerable_time, 0x4a8);
TH105_YUKARI_CHECK(bullet_invulnerable_time, 0x4ac);
TH105_YUKARI_CHECK(graze_time, 0x4ae);
TH105_YUKARI_CHECK(weather, 0x4b8);
TH105_YUKARI_CHECK(hand_count, 0x55a);
TH105_YUKARI_CHECK(cards_55c, 0x55c);
TH105_YUKARI_CHECK(skill_level_1, 0x605);
TH105_YUKARI_CHECK(skill_level_5, 0x609);
TH105_YUKARI_CHECK(byte_655, 0x655);
TH105_YUKARI_CHECK(corner_pushback, 0x6ac);
TH105_YUKARI_CHECK(input_horizontal, 0x6b4);
TH105_YUKARI_CHECK(input_vertical, 0x6b8);
TH105_YUKARI_CHECK(input_a, 0x6bc);
TH105_YUKARI_CHECK(input_b, 0x6c0);
TH105_YUKARI_CHECK(input_c, 0x6c4);
TH105_YUKARI_CHECK(input_d, 0x6c8);
TH105_YUKARI_CHECK(fighter_category, 0x72c);
TH105_YUKARI_CHECK(work_short_0, 0x730);
TH105_YUKARI_CHECK(work_short_1, 0x732);
TH105_YUKARI_CHECK(work_short_2, 0x734);
TH105_YUKARI_CHECK(work_short_3, 0x736);
TH105_YUKARI_CHECK(work_short_4, 0x738);
TH105_YUKARI_CHECK(work_float_0, 0x73c);
TH105_YUKARI_CHECK(work_float_1, 0x740);
TH105_YUKARI_CHECK(work_float_2, 0x744);
TH105_YUKARI_CHECK(work_flag_0, 0x750);
TH105_YUKARI_CHECK(work_flag_1, 0x751);
TH105_YUKARI_CHECK(control_word_0, 0x764);
TH105_YUKARI_CHECK(control_word_1, 0x766);
TH105_YUKARI_CHECK(control_delay, 0x768);
TH105_YUKARI_CHECK(control_phase, 0x76a);
TH105_YUKARI_CHECK(control_step, 0x76c);
TH105_YUKARI_CHECK(default_center_x, 0x7a0);
TH105_YUKARI_CHECK(default_center_y, 0x7a2);
TH105_YUKARI_CHECK(word_7a4, 0x7a4);
TH105_YUKARI_CHECK(word_7bc, 0x7bc);
TH105_YUKARI_CHECK(word_7be, 0x7be);
TH105_YUKARI_CHECK(word_7c0, 0x7c0);
TH105_YUKARI_CHECK(word_7c4, 0x7c4);
TH105_YUKARI_CHECK(word_7c6, 0x7c6);
#undef TH105_YUKARI_CHECK
}
