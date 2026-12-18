#pragma once
#include <stddef.h>

namespace th105 {
class RemiliaActionStateView;
int __fastcall initialize_fighter_phase_631e0(RemiliaActionStateView *);
extern int g_battle_difficulty;
unsigned __cdecl remilia_random(int);
unsigned __cdecl remilia_random_u32();
float __cdecl remilia_atan(float, float);
float __cdecl remilia_sine(float);
float __cdecl remilia_cosine(float);
float __fastcall remilia_surface(RemiliaActionStateView *);
unsigned char __fastcall remilia_on_surface(RemiliaActionStateView *);
struct RemiliaActionScratch { void reset(); void oriented_components(float, float); };

// Partial receiver; never instantiate as a recovered complete Character.
class RemiliaActionStateView {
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
    signed char classify_fighter_x_boundary();
    unsigned char advance();
    void zero_motion();
    void event(unsigned);
    void flip();
    unsigned char directional(int);
    void layout(float);
    int spawn(int, float, float, signed char, signed char, const void *, int);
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
    unsigned char pad_114[0x18];
    float rotation_z;
    unsigned char pad_130[0xc];
    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    unsigned char pad_148[0x20];
    RemiliaActionStateView *owner_fighter;
    unsigned char pad_16c[0x4];
    RemiliaActionStateView *opponent;
    unsigned char pad_174[0x8];
    unsigned char skill_index;
    unsigned char pad_17d[0x3];
    int collision_result;
    signed char remaining_hits;
    unsigned char pad_185[0x1];
    short hit_stop;
    unsigned char pad_188[0x2f6];
    unsigned char landing_slide;
    unsigned char byte_47f;
    unsigned char pad_480[0xa];
    short pending_time_stop;
    short time_stop;
    unsigned char pad_48e[0x1a];
    short melee_invulnerable_time;
    unsigned char pad_4aa[0x2];
    short bullet_invulnerable_time;
    short graze_time;
    unsigned char pad_4b0[0x8];
    int weather;
    unsigned char pad_4bc[0x149];
    signed char skill_level_1;
    unsigned char pad_606[0x3];
    signed char skill_level_5;
    signed char skill_level_6;
    signed char skill_level_7;
    unsigned char pad_60c[0x1];
    signed char skill_level_9;
    unsigned char pad_60e[0x47];
    unsigned char byte_655;
    unsigned char pad_656[0x5e];
    int input_horizontal;
    int input_vertical;
    int input_a;
    int input_b;
    int input_c;
    unsigned char pad_6c8[0x60];
    int secondary_command_flags;
    unsigned char fighter_category;
    unsigned char pad_72d[0x3];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    unsigned char pad_736[0x6];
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

    __forceinline bool entry(short seq) {
        return !sequence_time && !frame_timer && !frame_index && sequence_index == seq;
    }
    __forceinline void reset_action_scratch() {
        reinterpret_cast<RemiliaActionScratch *>(reinterpret_cast<unsigned char *>(this) + 4)->reset();
    }
    __forceinline void set_velocity_polar(float angle, float speed) {
        reinterpret_cast<RemiliaActionScratch *>(reinterpret_cast<unsigned char *>(this) + 4)->oriented_components(angle, speed);
    }
    __forceinline void dash_dust(bool reverse) {
        double base = position_x + 50.0;
        if (reverse) {
            effect(124, static_cast<float>(base - static_cast<float>(remilia_random_u32() % 100u)),
                   static_cast<float>(static_cast<float>(remilia_random_u32() % 200u) + position_y),
                   static_cast<unsigned char>(-facing), 1);
        } else {
            effect(124, static_cast<float>(base - static_cast<float>(remilia_random_u32() % 100u)),
                   static_cast<float>(static_cast<float>(remilia_random_u32() % 200u) + position_y),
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
    __forceinline void normal_jump(float vx, float vy) {
        if (!sequence_index) {
            landing();
            if (!sequence_index && !landing_slide) zero_motion();
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(crossed())) {
                set_action_and_finalize(10); position_y = remilia_surface(this); zero_motion(); return;
            }
        }
        advance();
        if (entry(1)) { velocity_x = vx; velocity_y = vy; acceleration_y = 0.95f; landing_slide = 0; }
    }
    __forceinline void spawn_offset(int object, int xoff, double height, float *p, int count) {
        spawn(object,
            xoff == 0 ? position_x : static_cast<float>(xoff * facing + static_cast<double>(position_x)),
            static_cast<float>(position_y + height),
            facing, 1, p, count);
    }
    __forceinline void recovery_jump(float vx, float vy) {
        if (!sequence_index || sequence_index == 3) landing();
        else { velocity_y -= acceleration_y; if (static_cast<unsigned char>(crossed())) { position_y = remilia_surface(this); zero_motion(); select_sequence(3); return; } }
        if (advance()) { if (fighter_category == 2) { set_action_and_finalize(700); melee_invulnerable_time = 3; bullet_invulnerable_time = 3; return; } set_action_and_finalize(0); if (input_vertical > 0) set_action_and_finalize(1); }
        if (sequence_index == 3 && frame_index == 2 && !frame_timer) ground_face();
        if (entry(1)) { velocity_y = vy; velocity_x = vx; acceleration_y = 0.75f; }
    }
    __forceinline void decelerate(double amount, bool clear) {
        velocity_x = static_cast<float>(velocity_x - amount);
        if (velocity_x < 0.0f) { velocity_x = 0.0f; if (clear) landing_slide = 0; }
    }
    __forceinline void packet848(float mode) {
        float p[3] = {0.0f, 0.0f, mode}; spawn(848, position_x, position_y, facing, 1, p, 3);
    }
    __forceinline void interval_clear() {
        if (collision_result && ++work_short_0 > 5) { collision_result = 0; work_short_0 = 0; }
    }
    __forceinline void aim800(float low, float high) {
        work_float_2 = -remilia_atan(opponent->position_y - position_y, static_cast<float>((opponent->position_x - position_x) * static_cast<double>(facing)));
        if (work_float_2 < static_cast<double>(low)) work_float_2 = low;
        if (work_float_2 > high) work_float_2 = high;
    }
    __forceinline void charge(int xoff, double y) {
        effect(62,
            xoff == 0 ? position_x : xoff < 0 ? static_cast<float>(position_x - (-xoff) * facing) : static_cast<float>(xoff * facing + static_cast<double>(position_x)),
            static_cast<float>(position_y + y), static_cast<unsigned char>(facing), 1);
        next_sequence_block();
    }
    __forceinline void fan800(int count, int random_range, double bias, double speed, int x, double y) {
        float p[3];
        for (int n = 0; n < count; ++n) { p[0] = static_cast<float>(static_cast<double>(static_cast<float>(remilia_random(random_range))) + (work_float_2 - bias)); p[1] = static_cast<float>(n + speed); p[2] = 0.0f; spawn_offset(800, x, y, p, 3); }
    }
    __forceinline void shot800(float low, float high, int count, int range, double bias, double speed, int x, double y, bool air) {
        collision_result = 1; aim800(low, high); counter(200, 45);
        if (air) { velocity_x = -4.0f; velocity_y = 9.0f; acceleration_y = 0.65f; }
        charge_card_gauge(30); dispatch_character_wave_handle(0); fan800(count, range, bias, speed, x, y);
    }
    __forceinline void air800(float low, float high, int x, double y) {
        if (sequence_index == 2) landing();
        if (!input_b) work_flag_0 = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(crossed()) && sequence_index < 2) { select_sequence(2); byte_47f = 0; position_y = remilia_surface(this); zero_motion(); return; }
        if (advance()) set_action_and_finalize(0);
        if (entry(1) || entry(2)) { set_action_and_finalize(9); return; }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && work_flag_0 == 1) { charge(-22, 96.0); return; }
            if (!frame_timer && frame_index == 4) shot800(low, high, 6, 20, 10.0, 15.0, x, y, true);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) shot800(low, high, 10, 30, 15.0, 10.0, x, y, true);
    }
    __forceinline void packet801(float angle, float speed, int x, double y) {
        float p[3] = {angle, speed, 0.0f}; spawn_offset(801, x, y, p, 3); dispatch_character_wave_handle(1);
    }
    __forceinline void start801(int x, double y, float angle) {
        collision_result = 1; counter(200, 60); charge_card_gauge(50); packet801(angle, 12.0f, x, y);
    }
    __forceinline void ring810() {
        float p[3]; p[2] = 0.0f; p[1] = 30.0f;
        for (float n = 0.0f; n < 8.0f; n = static_cast<float>(n + 1.0)) { p[0] = static_cast<float>(static_cast<double>(static_cast<float>(remilia_random(25))) + n * 45.0); signed char layer = static_cast<signed char>(2 * (remilia_sine(p[0]) >= 0.0) - 1); spawn(810, position_x, position_y, facing, layer, p, 3); }
    }
    __forceinline void packet811(float mode) {
        float p[3] = {0.0f, 0.0f, mode}; spawn(811, position_x, position_y, facing, 1, p, 3);
    }
    __forceinline void ring815(float speed, bool charged) {
        dispatch_character_wave_handle(11); collision_result = 1; counter(200, 120); charge_card_gauge(50);
        switch (skill_level_1) { case 0: work_float_1 = charged ? 5.0f : 3.0f; break; case 1: case 2: case 3: work_float_1 = charged ? 6.0f : 4.0f; break; case 4: work_float_1 = charged ? 7.0f : 5.0f; break; }
        float p[4]; for (float n = 0.0f; static_cast<double>(n) < work_float_1; n = static_cast<float>(n + 1.0)) { p[0] = static_cast<float>(360.0 * n / work_float_1); p[1] = speed; p[2] = 0.0f; p[3] = static_cast<float>(n * 5.0 + 60.0); spawn_offset(815, 40, 102.0, p, 4); }
        p[2] = 2.0f; spawn_offset(815, 40, 102.0, p, 3); p[2] = 3.0f; spawn_offset(815, 40, 102.0, p, 3);
    }
    __forceinline void ground815(int &control, float speed) {
        landing(); skill_index = 1; if (!control) work_flag_0 = 0; if (advance()) set_action_and_finalize(0); if (entry(1)) { set_action_and_finalize(0); return; }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && work_flag_0) { charge(0, 107.0); return; }
            if (!frame_timer && frame_index == 5) ring815(speed, false);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 3) ring815(speed, true);
    }
    __forceinline void ground816(int &control) {
        landing(); skill_index = 5; if (!control) work_flag_0 = 0;
        if (sequence_index == 2 && (sequence_time >= 10 * (skill_level_5 + 1) || !work_flag_0)) { next_sequence_block(); return; }
        if (advance()) set_action_and_finalize(0); if (entry(1)) { float p[4] = {0.0f, 0.0f, 0.0f, 0.0f}; spawn_offset(816, 20, 100.0, p, 4); p[2] = 1.0f; spawn_offset(816, 20, 100.0, p, 4); dispatch_character_wave_handle(16); counter(200, 120); charge_card_gauge(50); }
    }
    __forceinline void fan817(double offset, bool charged) {
        collision_result = 1; counter(200, 120); dispatch_character_wave_handle(20); charge_card_gauge(50); aim800(-15.0f, 0.0f);
        float p[3];
        if (charged) {
            for (float n = 0.0f; n < 6.0f; n = static_cast<float>(n + 1.0)) {
                p[0] = offset == 0.0 ? static_cast<float>(work_float_2 - n * 6.0) : static_cast<float>(work_float_2 - n * 6.0 - offset); p[1] = 35.0f; p[2] = 0.0f;
                spawn(817,
                    static_cast<float>((remilia_cosine(-p[0]) * 200.0 - 120.0) * facing + position_x),
                    static_cast<float>(remilia_sine(-p[0]) * 200.0 + position_y + 100.0),
                    facing, 1, p, 4);
            }
        } else {
            for (float n = 0.0f; n < skill_level_9 + 1; n = static_cast<float>(n + 1.0)) {
                p[0] = offset == 0.0 ? static_cast<float>(work_float_2 - n * 6.0) : static_cast<float>(work_float_2 - n * 6.0 - offset); p[1] = 35.0f; p[2] = 0.0f;
                spawn(817,
                    static_cast<float>((remilia_cosine(-p[0]) * 200.0 - 120.0) * facing + position_x),
                    static_cast<float>(remilia_sine(-p[0]) * 200.0 + position_y + 100.0),
                    facing, 1, p, 4);
            }
        }
    }
    __forceinline void ground817(int &control, double offset) {
        landing(); skill_index = 9; if (!control) work_flag_0 = 0; if (advance()) set_action_and_finalize(0); if (entry(1)) { set_action_and_finalize(0); return; }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 10 && work_flag_0) { charge(-140, 160.0); return; }
            if (!frame_timer && frame_index == 12) fan817(offset, false);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 3) fan817(offset, true);
    }
    __forceinline void ground821(float angle) {
        landing(); skill_index = 6; if (advance()) set_action_and_finalize(0);
        if (!sequence_index && !frame_timer && frame_index == 2) { charge_card_gauge(50); counter(200, 120); collision_result = 1; float p[3] = {angle, 20.0f, 4.0f}; if (skill_level_6 <= 3) p[2] = 3.0f; if (skill_level_6 <= 1) p[2] = 0.0f; spawn_offset(821, 110, 227.0, p, 3);
            p[0] = 0.0f; p[1] = 0.5f; p[2] = 2.0f; spawn(821, static_cast<float>(80 * facing + static_cast<double>(position_x)), position_y, facing, -1, p, 3); dispatch_character_wave_handle(23); }
    }
    __forceinline void diving826(float vx) {
        if (sequence_index == 6) landing();
        if (sequence_index == 3) {
            if (!(sequence_time % 2)) { float p[3] = {0.0f, 0.0f, 3.0f}; spawn(826, position_x, static_cast<float>(position_y + 100.0), facing, -1, p, 3); }
            if (static_cast<unsigned char>(crossed())) {
                next_sequence_block(); layout(8.0f); dispatch_character_wave_handle(18); position_y = remilia_surface(this);
                velocity_x = -15.0f; velocity_y = 12.5f; acceleration_y = 0.5f;
                float p[3] = {0.0f, 0.0f, 0.0f}; spawn(826, position_x, position_y, facing, -1, p, 3);
                p[1] = 15.0f; p[2] = 1.0f;
                for (float n = 0.0f; n < 6.0f; n = static_cast<float>(n + 1.0)) {
                    p[0] = static_cast<float>(static_cast<double>(static_cast<float>(remilia_random(30))) + (n * 60.0 + 30.0));
                    if (p[0] >= 0.0f && p[0] <= 180.0f) spawn(826, position_x, position_y, facing, 1, p, 3);
                    else spawn(826, position_x, position_y, facing, -1, p, 3);
                }
                p[0] = 0.0f; p[1] = 50.0f; p[2] = 6.0f;
                if (skill_level_7 <= 3) { p[1] = 42.5f; p[2] = 4.0f; }
                if (skill_level_7 <= 1) { p[1] = 35.0f; p[2] = 4.0f; }
                spawn(826, static_cast<float>(50 * facing + static_cast<double>(position_x)), position_y, facing, 1, p, 3);
                spawn(826, static_cast<float>(50 * facing + static_cast<double>(position_x)), position_y, static_cast<signed char>(-facing), 1, p, 3);
            }
        }
        if (sequence_index == 4 || sequence_index == 5) {
            velocity_x = static_cast<float>(velocity_x + 0.5); if (velocity_x > 0.0f) velocity_x = 0.0f;
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(crossed())) { zero_motion(); position_y = remilia_surface(this); select_sequence(6); return; }
        }
        skill_index = 7; if (advance()) set_action_and_finalize(0);
        if (entry(1)) { counter(200, 120); dispatch_character_wave_handle(13); velocity_x = vx; velocity_y = static_cast<float>((700.0 - position_y) * static_cast<double>(0.05f)); }
        if (entry(2)) zero_motion();
        if (entry(3)) { float p[3] = {0.0f, 0.0f, 2.0f}; spawn(826, position_x, position_y, facing, 1, p, 3); velocity_y = -50.0f; charge_card_gauge(50); }
    }
    __forceinline void spell_flash(int xoff, double height, int outcome) {
        pending_time_stop = 40; event(23);
        effect(115,
            xoff < 0 ? static_cast<float>(position_x - (-xoff * facing))
                : xoff ? static_cast<float>(xoff * facing + static_cast<double>(position_x)) : position_x,
            static_cast<float>(position_y + height), static_cast<unsigned char>(facing), 1);
        sequence_window(0, outcome, 60); secondary_cycle();
    }
    __forceinline void hover(double height) {
        position_y = static_cast<float>(remilia_surface(this) + height - work_float_0);
        if (work_float_0 != 0.0f) work_float_0 = static_cast<float>(work_float_0 * static_cast<double>(0.95f));
        if (work_float_0 <= 1.0f) work_float_0 = 0.0f;
    }
    __forceinline void contact_interval() {
        if (collision_result && remaining_hits > 0 && ++work_short_1 >= 3) { work_short_1 = 0; collision_result = 0; }
    }
    __forceinline void aim_unbounded() {
        work_float_2 = -remilia_atan(opponent->position_y - position_y, static_cast<float>((opponent->position_x - position_x) * static_cast<double>(facing)));
    }
    __forceinline void random902(int range) {
        dispatch_character_wave_handle(58);
        float p[3]; p[0] = static_cast<float>(remilia_random(360)); p[1] = static_cast<float>(static_cast<double>(static_cast<float>(remilia_random(range))) * static_cast<double>(0.1f) + 4.0); p[2] = 0.0f; spawn_offset(902, 30, 90.0, p, 3);
    }
    __forceinline void ring902(float *p, int count) {
        for (float n = 0.0f; n < count; n = static_cast<float>(n + 1.0)) {
            p[0] = static_cast<float>(remilia_random(360)); p[1] = static_cast<float>(static_cast<double>(static_cast<float>(remilia_random(12))) + 18.0); p[2] = 1.0f;
            spawn(902,
                static_cast<float>(remilia_cosine(static_cast<float>(180.0 - p[0])) * (p[1] * 60.0) * facing + position_x),
                static_cast<float>(remilia_sine(static_cast<float>(180.0 - p[0])) * (p[1] * 60.0) + (static_cast<double>(position_y) + 100.0)),
                facing, 1, p, 3);
        }
    }
    __forceinline void burst902(float *p, int count, double bias) {
        for (float n = 0.0f; n < count; n = static_cast<float>(n + 1.0)) { p[0] = static_cast<float>(remilia_random(360)); p[1] = static_cast<float>(static_cast<double>(static_cast<float>(remilia_random(10))) + bias); p[2] = 5.0f; spawn_offset(902, 0, 100.0, p, 3); }
    }
    __forceinline void teleport902(float vx, float vy) {
        if (sequence_index == 1 || sequence_index == 2) {
            if (sequence_time <= 60) {
                switch (g_battle_difficulty) {
                case 3: if (!(sequence_time % 3)) random902(100); break;
                case 2: if (!(sequence_time % 4)) random902(80); break;
                case 1: if (!(sequence_time % 6)) random902(60);
                case 0: if (!(sequence_time % 10)) random902(40); break;
                }
            }
            if (sequence_time >= 50) { if (color_alpha >= 10) color_alpha -= 10; else { select_sequence(3); color_alpha = 255; zero_motion(); return; } }
        }
        if (sequence_index == 3) {
            if (sequence_time == 45) {
                position_x = opponent->position_x; position_y = opponent->position_y; dispatch_character_wave_handle(59);
                float p[3]; switch (g_battle_difficulty) { case 3: ring902(p, 20); break; case 2: ring902(p, 15); break; case 1: ring902(p, 10); break; case 0: ring902(p, 10); break; }
            }
            if (sequence_time == 85) {
                dispatch_character_wave_handle(60); float p[3];
                switch (g_battle_difficulty) { case 3: burst902(p, 25, 1.0); break; case 2: burst902(p, 18, 2.0); break; case 1: burst902(p, 12, 2.0); break; }
                p[0] = 0.0f; p[1] = 0.0f; p[2] = 2.0f;
                spawn_offset(902, 0, 100.0, p, 3); spawn_offset(902, 0, 100.0, p, 3); spawn_offset(902, 0, 100.0, p, 3);
                p[2] = 4.0f; spawn_offset(902, 0, 100.0, p, 3); p[2] = 3.0f;
                for (float n = 0.0f; n < 8.0f; n = static_cast<float>(n + 1.0)) { p[0] = static_cast<float>(remilia_random(360)); p[1] = static_cast<float>(static_cast<double>(static_cast<float>(remilia_random(22))) + 8.0); spawn_offset(902, 0, 100.0, p, 3); }
                select_sequence(4); return;
            }
        }
        if (advance()) { if (static_cast<unsigned char>(crossed())) set_action_and_finalize(700); else { set_action_and_finalize(704); acceleration_y = 0.3f; } }
        if (entry(1)) { velocity_x = vx; velocity_y = vy; }
    }
    __forceinline void spell_finish() {
        texture(2, -1); copy_health(); control_step = 0; control_phase = 1; control_word_1 = 0; control_delay = 0; control_word_0 = 0; event(23);
    }
    __forceinline void ring903(float *p, int count, double step) {
        float angle = static_cast<float>(remilia_random(360));
        for (float n = 0.0f; n < count; n = static_cast<float>(n + 1.0)) { p[0] = static_cast<float>(n * step + angle); p[1] = 0.0f; p[2] = 0.0f; spawn_offset(903, 0, 230.0, p, 3); }
    }
    __forceinline void burst903(float *p, int count, double bias) {
        for (float n = 0.0f; n < count; n = static_cast<float>(n + 1.0)) { p[0] = static_cast<float>(remilia_random(360)); p[1] = static_cast<float>(static_cast<double>(static_cast<float>(remilia_random(40))) * static_cast<double>(0.1f) + bias); p[2] = 3.0f; spawn_offset(903, 0, 230.0, p, 3); }
    }
};

#define TH105_REMILIA_CHECK(field, off) typedef char remilia_check_##field[offsetof(RemiliaActionStateView, field) == (off) ? 1 : -1]
TH105_REMILIA_CHECK(position_x, 0x0ec);
TH105_REMILIA_CHECK(position_y, 0x0f0);
TH105_REMILIA_CHECK(velocity_x, 0x0f4);
TH105_REMILIA_CHECK(velocity_y, 0x0f8);
TH105_REMILIA_CHECK(acceleration_y, 0x100);
TH105_REMILIA_CHECK(facing, 0x104);
TH105_REMILIA_CHECK(center_x, 0x108);
TH105_REMILIA_CHECK(center_y, 0x10c);
TH105_REMILIA_CHECK(color_alpha, 0x113);
TH105_REMILIA_CHECK(rotation_z, 0x12c);
TH105_REMILIA_CHECK(current_action, 0x13c);
TH105_REMILIA_CHECK(sequence_index, 0x13e);
TH105_REMILIA_CHECK(frame_index, 0x140);
TH105_REMILIA_CHECK(frame_timer, 0x142);
TH105_REMILIA_CHECK(sequence_time, 0x144);
TH105_REMILIA_CHECK(owner_fighter, 0x168);
TH105_REMILIA_CHECK(opponent, 0x170);
TH105_REMILIA_CHECK(skill_index, 0x17c);
TH105_REMILIA_CHECK(collision_result, 0x180);
TH105_REMILIA_CHECK(remaining_hits, 0x184);
TH105_REMILIA_CHECK(hit_stop, 0x186);
TH105_REMILIA_CHECK(landing_slide, 0x47e);
TH105_REMILIA_CHECK(byte_47f, 0x47f);
TH105_REMILIA_CHECK(pending_time_stop, 0x48a);
TH105_REMILIA_CHECK(time_stop, 0x48c);
TH105_REMILIA_CHECK(melee_invulnerable_time, 0x4a8);
TH105_REMILIA_CHECK(bullet_invulnerable_time, 0x4ac);
TH105_REMILIA_CHECK(graze_time, 0x4ae);
TH105_REMILIA_CHECK(weather, 0x4b8);
TH105_REMILIA_CHECK(skill_level_1, 0x605);
TH105_REMILIA_CHECK(skill_level_5, 0x609);
TH105_REMILIA_CHECK(skill_level_6, 0x60a);
TH105_REMILIA_CHECK(skill_level_7, 0x60b);
TH105_REMILIA_CHECK(skill_level_9, 0x60d);
TH105_REMILIA_CHECK(byte_655, 0x655);
TH105_REMILIA_CHECK(input_horizontal, 0x6b4);
TH105_REMILIA_CHECK(input_vertical, 0x6b8);
TH105_REMILIA_CHECK(input_a, 0x6bc);
TH105_REMILIA_CHECK(input_b, 0x6c0);
TH105_REMILIA_CHECK(input_c, 0x6c4);
TH105_REMILIA_CHECK(secondary_command_flags, 0x728);
TH105_REMILIA_CHECK(fighter_category, 0x72c);
TH105_REMILIA_CHECK(work_short_0, 0x730);
TH105_REMILIA_CHECK(work_short_1, 0x732);
TH105_REMILIA_CHECK(work_short_2, 0x734);
TH105_REMILIA_CHECK(work_float_0, 0x73c);
TH105_REMILIA_CHECK(work_float_1, 0x740);
TH105_REMILIA_CHECK(work_float_2, 0x744);
TH105_REMILIA_CHECK(work_flag_0, 0x750);
TH105_REMILIA_CHECK(work_flag_1, 0x751);
TH105_REMILIA_CHECK(control_word_0, 0x764);
TH105_REMILIA_CHECK(control_word_1, 0x766);
TH105_REMILIA_CHECK(control_delay, 0x768);
TH105_REMILIA_CHECK(control_phase, 0x76a);
TH105_REMILIA_CHECK(control_step, 0x76c);
TH105_REMILIA_CHECK(default_center_x, 0x7a0);
TH105_REMILIA_CHECK(default_center_y, 0x7a2);
#undef TH105_REMILIA_CHECK
}
