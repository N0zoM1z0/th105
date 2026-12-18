#include <stddef.h>

namespace th105 {
int __cdecl selector_random_roll(int limit);
unsigned __cdecl mt19937_next_u32();
float __cdecl atan2_degrees(float y, float x);
float __cdecl lookup_orientation_sine_quantized_abs(float phase);
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);
float __cdecl absolute_scalar_float(float value);
extern int g_battle_difficulty;

class IkuActionStateView;
float __fastcall stage_surface_height_at_x(IkuActionStateView *fighter);
int __fastcall is_y_at_or_below_stage_surface(IkuActionStateView *fighter);
struct IkuEventPairView { void *set_global_pair(float first, float second); };
struct IkuActionScratchView { void reset_fighter_action_scratch(); };

struct IkuPeerView {
    unsigned char reserved_000[0xec];
    float position_x;
    float position_y;
    unsigned char reserved_0f4[0x80];
    short health;
    unsigned char reserved_176[0x316];
    short time_stop;
};

class IkuActionStateView {
public:
    virtual void scalar_delete_slot_00();
    virtual int set_action_sequence_and_finalize(short action, int sequence);
    virtual int set_action_and_finalize(short action);
    virtual int select_sequence(int sequence);
    virtual int reset_sequence();
    virtual unsigned char next_sequence_block();
    virtual int previous_sequence_block();
    virtual int set_sequence_frame(short frame);
    virtual unsigned char next_sequence_frame();
    virtual int previous_sequence_frame();
    virtual void pure_slot_28() = 0;

    void dispatch_character_wave_handle(unsigned index);

    unsigned char resolve_stage_surface_landing_transition();
    int has_crossed_stage_surface_while_descending();
    unsigned char advance_frame_and_dispatch();
    void zero_velocity_acceleration();
    void publish_texture_state(signed char index, short duration);
    void face_opponent_and_flip_horizontal_velocity();
    void finalize_sequence_entry(int outcome);
    void copy_action_word_176_to_174();
    void dispatch_indexed_event_member(unsigned index);
    void dispatch_indexed_sequence_window_45c8b0(signed char index, int outcome, int token);
    void advance_secondary_event_effect_cycle();
    signed char set_shared_first_target(signed char enabled, float value);
    signed char set_shared_second_target(signed char enabled, float value);
    signed char set_shared_third_target(signed char enabled, float value);
    void emit_fighter_effect_433cc0(int effect, float x, float y, unsigned char direction, int trailing);
    int spawn_owned_object_via_manager(
        int object_id, float x, float y, signed char direction, int variant,
        const void *payload, int count);

    void consume_spirit(short amount, int floor_value);
    int charge_card_gauge(int amount);

    void dispatch_action_state_vslot28();
    void update_common_action_state();
    unsigned char try_dispatch_directional_action_208_210(int option);

    unsigned char reserved_004[0xe8];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char reserved_0fc[4];
    float acceleration_y;
    signed char facing;
    unsigned char reserved_105[0x0b];
    unsigned char color_blue;
    unsigned char color_green;
    unsigned char color_red;
    unsigned char reserved_113[0x29];
    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    unsigned char reserved_148[0x28];
    IkuPeerView *opponent;
    short health;
    unsigned char reserved_176[6];
    unsigned char skill_index;
    unsigned char reserved_17d[3];
    int collision_result;
    signed char remaining_hits;
    unsigned char reserved_185;
    short hit_stop;
    unsigned char reserved_188[0x2f6];
    unsigned char landing_slide;
    unsigned char reserved_47f[3];
    short spirit;
    unsigned char reserved_484[6];
    short pending_time_stop;
    unsigned char reserved_48c[0x1c];
    short melee_invulnerable_time;
    unsigned char reserved_4aa[2];
    short bullet_invulnerable_time;
    short graze_time;
    unsigned char reserved_4b0[8];
    int weather;
    unsigned char reserved_4bc[0x14a];
    signed char skill_level_2;
    unsigned char reserved_607[0x4e];
    unsigned char byte_655;
    unsigned char reserved_656[0x5e];
    int input_horizontal;
    int input_vertical;
    int input_a;
    int input_b;
    int input_c;
    int input_d;
    unsigned char reserved_6cc[0x60];
    unsigned char fighter_category;
    unsigned char reserved_72d[3];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    short work_short_3;
    short work_short_4;
    unsigned char reserved_73a[2];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    unsigned char reserved_748[8];
    unsigned char work_flag_0;
    unsigned char work_flag_1;
    unsigned char reserved_752[0x12];
    short control_word_0;
    short control_word_1;
    short control_delay;
    short control_phase;
    short control_step;
    unsigned char reserved_76e[0x1e];
    short expiry_flag;
    unsigned char reserved_78e[0x12];
    short default_center_x;
    short default_center_y;
    unsigned char reserved_7a4[0x0c];
    short word_7b0;
    short word_7b2;
    float field_7b4;

private:
    __forceinline int signed_facing() { return facing; }
    __forceinline signed char reverse_facing() { return static_cast<signed char>(-facing); }
    __forceinline unsigned random_roll(int limit) { return static_cast<unsigned>(selector_random_roll(limit)); }
    __forceinline bool sequence_entry(short sequence) {
        return sequence_time == 0 && frame_timer == 0
            && frame_index == 0 && sequence_index == sequence;
    }
    __forceinline void advance_or_action(short action) {
        if (advance_frame_and_dispatch())
            set_action_and_finalize(action);
    }
    __forceinline void begin_effect() {
        pending_time_stop = 40;
        dispatch_indexed_event_member(23);
    }
    __forceinline void finish_effect(int outcome) {
        dispatch_indexed_sequence_window_45c8b0(0, outcome, 60);
        advance_secondary_event_effect_cycle();
    }
    __forceinline void emit_860_triplet(bool reverse_first) {
        dispatch_character_wave_handle(14);
        float payload[3];
        payload[0] = static_cast<float>(random_roll(360));
        payload[1] = 12.0f;
        payload[2] = 0.0f;
        spawn_owned_object_via_manager(860, position_x,
            static_cast<float>(position_y + 275.0),
            reverse_first ? reverse_facing() : facing, 1, payload, 3);
        payload[2] = 5.0f;
        spawn_owned_object_via_manager(860, position_x,
            static_cast<float>(position_y + 275.0), reverse_facing(), 1, payload, 3);
        payload[2] = 6.0f;
        spawn_owned_object_via_manager(860, position_x,
            static_cast<float>(position_y + 275.0), reverse_facing(), 1, payload, 3);
    }
    __forceinline void emit_six_ring(float speed, bool ahead, float *payload) {
        for (int angle = 0; angle < 360; angle += 60) {
            unsigned roll = random_roll(30);
            payload[0] = static_cast<float>(angle + 30.0 + static_cast<float>(roll));
            payload[1] = speed;
            payload[2] = 2.0f;
            if (payload[0] >= 0.0f && payload[0] <= 180.0f) {
                spawn_owned_object_via_manager(815,
                    ahead ? static_cast<float>(signed_facing() * 55) + position_x : position_x,
                    position_y, facing, 1, payload, 3);
            } else {
                spawn_owned_object_via_manager(815,
                    ahead ? static_cast<float>(signed_facing() * 55) + position_x : position_x,
                    position_y, facing, -1, payload, 3);
            }
        }
    }
    __forceinline void emit_six_ring(float speed, bool ahead) {
        float payload[3];
        emit_six_ring(speed, ahead, payload);
    }
    __forceinline void emit_920_ring(float speed, double offset, float *payload) {
        // Unlike the integer ring above, the target stores this loop carrier
        // as float and increments it with a floating addition.
        for (float ray = 0.0f; ray < 12.0f; ray += 1.0f) {
            payload[0] = static_cast<float>(offset == 0.0 ? ray * 30.0 : ray * 30.0 + offset);
            payload[1] = speed;
            payload[2] = 7.0f;
            spawn_owned_object_via_manager(920, position_x,
                static_cast<float>(position_y + 100.0), facing, 1, payload, 3);
        }
    }
    __forceinline void clamp_x(float upper, float lower) {
        if (velocity_x > upper) velocity_x = upper;
        if (velocity_x < lower) velocity_x = lower;
    }
    __forceinline void clamp_y(float upper, float lower) {
        if (velocity_y > upper) velocity_y = upper;
        if (velocity_y < lower) velocity_y = lower;
    }
    __forceinline void steer(bool fixed_limit) {
        ++work_short_2;
        float x = static_cast<float>(signed_facing()) * (opponent->position_x - position_x);
        // Keep X's rounded argument ahead of Y evaluation. The peer Y field
        // is a reference, without an accessor-return temporary.
        const float &peer_y = opponent->position_y;
        work_float_2 = -atan2_degrees(static_cast<float>(peer_y - position_y), x);
        // Raw code uses FCHS twice, with no subtraction/decrement by one.
        velocity_x = static_cast<float>(
            lookup_orientation_cosine_quantized_abs(-work_float_2) * 0.5 + velocity_x);
        if (fixed_limit) clamp_x(5.0f, -5.0f);
        velocity_y = static_cast<float>(
            lookup_orientation_sine_quantized_abs(-work_float_2) * 0.5 + velocity_y);
        if (fixed_limit) {
            clamp_y(5.0f, -5.0f);
        } else {
            // Each target mode tests the X upper bound before joining the
            // remaining clamp operations; do not select a pair of limits first.
            if (g_battle_difficulty == 3) {
                clamp_x(6.0f, -6.0f);
                clamp_y(6.0f, -6.0f);
            } else if (g_battle_difficulty == 0) {
                clamp_x(4.0f, -4.0f);
                clamp_y(4.0f, -4.0f);
            } else {
                clamp_x(5.0f, -5.0f);
                clamp_y(5.0f, -5.0f);
            }
        }
        face_opponent_and_flip_horizontal_velocity();
    }
    __forceinline void restore_surface_motion() {
        position_y = stage_surface_height_at_x(this);
        zero_velocity_acceleration();
    }
    __forceinline void emit_object818(float *payload) {
        // The target rounds each coordinate to float before passing it. Keep
        // signed facing for the offset and its raw byte for the direction.
        spawn_owned_object_via_manager(
            818, static_cast<float>(static_cast<signed char>(facing) * 99)
                     + position_x,
            static_cast<float>(position_y + 145.0),
            facing, 1, payload, 3);
    }

    __forceinline void emit_object818_phase(int count) {
        if (work_short_1 % 6 == 0 && work_short_2 < count) {
            float payload[3];
            payload[2] = 0.0f;
            // These are separate tests in the target. Re-read state and
            // coordinates after each call, rather than caching a pair.
            if (work_short_2 == 0) {
                payload[0] = -30.0f;
                payload[1] = 10.0f;
                emit_object818(payload);
                payload[0] = -15.0f;
                emit_object818(payload);
            }
            if (work_short_2 == 1) {
                payload[0] = -20.0f;
                payload[1] = 20.0f;
                emit_object818(payload);
                payload[0] = -10.0f;
                emit_object818(payload);
            }
            if (work_short_2 == 2) {
                payload[0] = -10.0f;
                payload[1] = 30.0f;
                emit_object818(payload);
                payload[0] = -5.0f;
                emit_object818(payload);
            }
            if (count == 4 && work_short_2 == 3) {
                payload[0] = -5.0f;
                payload[1] = 40.0f;
                emit_object818(payload);
                payload[0] = -2.5f;
                emit_object818(payload);
            }
            ++work_short_2;
        }
        ++work_short_1;
    }

    __forceinline void start_object818_emission(bool second_variant) {
        work_short_0 = 1;
        consume_spirit(200, 120);
        // 566/568 publish +180 before the scaled-counter helper; 565/567
        // publish it afterwards. Preserve the observed call/store ordering.
        if (second_variant)
            collision_result = 1;
        charge_card_gauge(50);
        if (!second_variant)
            collision_result = 1;
        dispatch_character_wave_handle(18);
    }
    __forceinline void advance_spell_frame() {
        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);
    }
    __forceinline void begin_spell_effect() {
        pending_time_stop = 40;
        dispatch_indexed_event_member(23);
    }
    __forceinline void finish_spell_effect(int outcome) {
        dispatch_indexed_sequence_window_45c8b0(0, outcome, 60);
        advance_secondary_event_effect_cycle();
    }
    __forceinline void emit_object860_triplet(bool reverse_first) {
        dispatch_character_wave_handle(14);
        float payload[3];
        payload[0] = static_cast<float>(random_roll(360));
        payload[1] = 12.0f;
        payload[2] = 0.0f;
        spawn_owned_object_via_manager(860, position_x,
            static_cast<float>(position_y + 275.0),
            reverse_first ? reverse_facing() : facing, 1, payload, 3);
        payload[2] = 5.0f;
        spawn_owned_object_via_manager(860, position_x,
            static_cast<float>(position_y + 275.0), reverse_facing(), 1, payload, 3);
        payload[2] = 6.0f;
        spawn_owned_object_via_manager(860, position_x,
            static_cast<float>(position_y + 275.0), reverse_facing(), 1, payload, 3);
    }
    __forceinline void emit_upper_object(int object, float *payload) {
        spawn_owned_object_via_manager(object,
            static_cast<float>(signed_facing() * 99) + position_x,
            static_cast<float>(position_y + 145.0),
            facing, 1, payload, 3);
    }
    __forceinline void emit_813_aimed(int variant) {
        float x = static_cast<float>(signed_facing()) * (opponent->position_x - position_x);
        const float &peer_y = opponent->position_y;
        work_float_2 = -atan2_degrees(static_cast<float>(peer_y - position_y), x);
        if (variant == 1) {
            if (work_float_2 < -60.0) work_float_2 = -60.0f;
            if (work_float_2 > -45.0f) work_float_2 = -45.0f;
        } else if (variant == 2) {
            if (work_float_2 < 45.0f) work_float_2 = 45.0f;
            if (work_float_2 > 60.0) work_float_2 = 60.0f;
        } else {
            if (work_float_2 < -10.0f) work_float_2 = -10.0f;
            if (work_float_2 > 10.0f) work_float_2 = 10.0f;
        }
        charge_card_gauge(50);
        float payload[3] = {variant == 1 ? -45.0f : variant == 2 ? 45.0f : 0.0f, 17.5f, 0.0f};
        emit_upper_object(813, payload);
        collision_result = 1;
        dispatch_character_wave_handle(14);
        consume_spirit(200, 120);
    }
    __forceinline void emit_823(bool second, bool wave_first) {
        float payload[3] = {second ? -2.0f : 2.0f, 0.0f, 2.0f};
        emit_upper_object(823, payload);
        collision_result = 1;
        // Only airborne573 publishes the wave before the scaled counter.
        if (wave_first) dispatch_character_wave_handle(22);
        charge_card_gauge(50);
        if (!wave_first) dispatch_character_wave_handle(22);
        consume_spirit(200, 120);
    }
    __forceinline bool middle_frame(short frame) {
        return frame_timer == 0 && frame_index == frame;
    }
    __forceinline void middle_decelerate(double amount) {
        velocity_x = static_cast<float>(velocity_x - amount);
        if (velocity_x < 0.0f) velocity_x = 0.0f;
    }
    __forceinline void middle_cost(int floor, int scaled) {
        consume_spirit(200, floor);
        charge_card_gauge(scaled);
    }
    __forceinline void spawn_middle(int object, int ahead, double height, float *payload) {
        spawn_owned_object_via_manager(object,
            ahead == 0 ? position_x : static_cast<float>(signed_facing() * ahead) + position_x,
            static_cast<float>(position_y + height), facing, 1, payload, 3);
    }
    __forceinline void middle_ring(int object, int ahead, float speed, bool on_surface, float *payload) {
        for (int angle = 0; angle < 360; angle += 60) {
            unsigned roll = random_roll(30);
            payload[0] = static_cast<float>(angle + 30.0 + static_cast<float>(roll));
            payload[1] = speed;
            payload[2] = 2.0f;
            if (payload[0] >= 0.0f && payload[0] <= 180.0f) {
                spawn_owned_object_via_manager(object,
                    ahead == 0 ? position_x : static_cast<float>(signed_facing() * ahead) + position_x,
                    on_surface ? stage_surface_height_at_x(this) : position_y,
                    facing, 1, payload, 3);
            } else {
                spawn_owned_object_via_manager(object,
                    ahead == 0 ? position_x : static_cast<float>(signed_facing() * ahead) + position_x,
                    on_surface ? stage_surface_height_at_x(this) : position_y,
                    facing, -1, payload, 3);
            }
        }
    }
    __forceinline void middle_ring(int object, int ahead, float speed, bool on_surface) {
        float payload[3];
        middle_ring(object, ahead, speed, on_surface, payload);
    }
    __forceinline void middle_fan800(int ahead, double height, double first, int step, int limit) {
        float payload[3] = {0.0f, 8.0f, 0.0f};
        for (int ray = 0; ray < limit; ray += step) {
            payload[0] = static_cast<float>(first - ray);
            spawn_owned_object_via_manager(800,
                static_cast<float>(signed_facing() * ahead) + position_x,
                static_cast<float>(position_y + height),
                facing, 1, payload, 3);
        }
    }
    __forceinline void middle_scatter801(bool second_sequence) {
        float payload[3] = {second_sequence ? 15.0f : 10.0f, 35.0f, 3.0f};
        spawn_middle(801, 70, 140.0, payload);
        payload[0] = second_sequence ? 0.0f : -10.0f;
        spawn_middle(801, 70, 140.0, payload);
        payload[0] = second_sequence ? -15.0f : 20.0f;
        spawn_middle(801, 70, 140.0, payload);
        payload[0] = second_sequence ? 35.0f : -20.0f;
        spawn_middle(801, 70, 140.0, payload);
        if (second_sequence) {
            payload[0] = -35.0f;
            spawn_middle(801, 70, 140.0, payload);
        }
    }

    __forceinline void opening_brake(double amount, bool clear_motion) {
        if (velocity_x > 0.0f) {
            velocity_x = static_cast<float>(velocity_x - amount);
            if (velocity_x < 0.0f) {
                if (clear_motion) zero_velocity_acceleration();
                else velocity_x = 0.0f;
                if (clear_motion) landing_slide = 0;
            }
        }
        // Keep this second independent test after the first possible store/call.
        if (velocity_x < 0.0f) {
            velocity_x = static_cast<float>(velocity_x + amount);
            if (velocity_x > 0.0f) {
                if (clear_motion) zero_velocity_acceleration();
                else velocity_x = 0.0f;
                if (clear_motion) landing_slide = 0;
            }
        }
    }
    __forceinline void opening_periodic_effect(bool reverse) {
        emit_fighter_effect_433cc0(124,
            static_cast<float>((static_cast<double>(position_x) + 50.0) - static_cast<float>(mt19937_next_u32() % 100U)),
            static_cast<float>(mt19937_next_u32() % 200U) + position_y,
            reverse ? static_cast<unsigned char>(reverse_facing()) : static_cast<unsigned char>(facing),
            1);
    }
    __forceinline void opening_effect_pair(bool reverse, bool ahead, double height) {
        emit_fighter_effect_433cc0(125,
            ahead ? static_cast<float>(signed_facing() * 80) + position_x : position_x,
            static_cast<float>(position_y + height),
            reverse ? static_cast<unsigned char>(reverse_facing()) : static_cast<unsigned char>(facing), 1);
        emit_fighter_effect_433cc0(126, position_x, static_cast<float>(position_y + height),
            reverse ? static_cast<unsigned char>(reverse_facing()) : static_cast<unsigned char>(facing), 1);
        dispatch_indexed_event_member(31);
    }
    __forceinline void opening_face_and_select_exit(int sequence) {
        if (facing == 1) {
            if (position_x > opponent->position_x) {
                facing = -1;
                velocity_x = -velocity_x;
                select_sequence(sequence);
            } else {
                select_sequence(sequence);
            }
        } else {
            if (position_x < opponent->position_x) {
                facing = reverse_facing();
                velocity_x = -velocity_x;
                select_sequence(sequence);
            } else {
                select_sequence(sequence);
            }
        }
    }
    __forceinline void opening_face_and_select_exit_frame(int sequence) {
        if (facing == 1) {
            if (position_x > opponent->position_x) {
                facing = -1;
                velocity_x = -velocity_x;
                select_sequence(sequence);
                set_sequence_frame(work_short_0);
            } else {
                select_sequence(sequence);
                set_sequence_frame(work_short_0);
            }
        } else {
            if (position_x < opponent->position_x) {
                facing = reverse_facing();
                velocity_x = -velocity_x;
                select_sequence(sequence);
                set_sequence_frame(work_short_0);
            } else {
                select_sequence(sequence);
                set_sequence_frame(work_short_0);
            }
        }
    }
};

void IkuActionStateView::dispatch_action_state_vslot28()
{
    default_center_x = 0;
    default_center_y = 117;
    if (health <= 0 || opponent->health < 0) word_7b0 = 0;
    if (word_7b0 > 0) --word_7b0;
    if (current_action > 149 && current_action < 159 && work_flag_1 == 0) {
        work_flag_1 = 1;
        if (current_action > 149 && current_action < 154) {
            spawn_owned_object_via_manager(998, static_cast<float>(signed_facing() * 71) + position_x,
                static_cast<float>(position_y + 137.0), facing, 1, 0, 0);
        }
        if (current_action > 153 && current_action < 158) {
            spawn_owned_object_via_manager(998, static_cast<float>(signed_facing() * 58) + position_x,
                static_cast<float>(position_y + 87.0), facing, 1, 0, 0);
        }
        if (current_action == 158) {
            spawn_owned_object_via_manager(998, static_cast<float>(signed_facing() * 43) + position_x,
                static_cast<float>(position_y + 136.0), facing, 1, 0, 0);
        }
    }
    if (hit_stop != 0 || opponent->time_stop != 0) return;
    switch (current_action) {
    case 0: {
        resolve_stage_surface_landing_transition();
        if (velocity_x == 0.0f) landing_slide = 0;
        if (!landing_slide) zero_velocity_acceleration();
        else opening_brake(0.5, true);
        break;
    }

    case 1: {
        resolve_stage_surface_landing_transition();

        if (!landing_slide) zero_velocity_acceleration();
        else opening_brake(0.5, true);
        if (advance_frame_and_dispatch() && frame_index == 0) {
            set_action_and_finalize(2);
        }
        return;
    }

    case 2: {
        resolve_stage_surface_landing_transition();

        if (!landing_slide) zero_velocity_acceleration();
        else opening_brake(0.5, true);
        break;
    }

    case 3: {
        resolve_stage_surface_landing_transition();

        if (!landing_slide) zero_velocity_acceleration();
        else opening_brake(0.5, true);
        if (advance_frame_and_dispatch() && frame_index == 0) {
            set_action_and_finalize(0);
        }
        return;
    }

    case 4: {
        resolve_stage_surface_landing_transition();
        velocity_x = 2.5f;
        break;
    }

    case 5: {
        resolve_stage_surface_landing_transition();
        velocity_x = -3.0f;
        break;
    }

    case 6: {
        if (sequence_index == 0) {
            resolve_stage_surface_landing_transition();
            if (sequence_index == 0 && !landing_slide) zero_velocity_acceleration();
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action_and_finalize(10); { restore_surface_motion(); return; }
            }
        }
        advance_frame_and_dispatch();
        if (sequence_entry(1)) {
            velocity_x = 0.0f;
            velocity_y = 12.0f;
            acceleration_y = 0.35f; landing_slide = 0;
        }
        return;
    }

    case 7: {
        if (sequence_index == 0) {
            resolve_stage_surface_landing_transition();
            if (sequence_index == 0 && !landing_slide) zero_velocity_acceleration();
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action_and_finalize(10); { restore_surface_motion(); return; }
            }
        }
        advance_frame_and_dispatch();
        if (sequence_entry(1)) {
            velocity_x = 3.5f;
            velocity_y = 11.0f;
            acceleration_y = 0.35f; landing_slide = 0;
        }
        return;
    }

    case 8: {
        if (sequence_index == 0) {
            resolve_stage_surface_landing_transition();
            if (sequence_index == 0 && !landing_slide) zero_velocity_acceleration();
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action_and_finalize(10); { restore_surface_motion(); return; }
            }
        }
        advance_frame_and_dispatch();
        if (sequence_entry(1)) {
            velocity_x = -3.5f;
            velocity_y = 11.0f;
            acceleration_y = 0.35f; landing_slide = 0;
        }
        return;
    }

    case 9: {
        if (acceleration_y == 0.0f) acceleration_y = 0.6f;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) { set_action_and_finalize(10); restore_surface_motion(); return; }
        break;
    }

    case 10: {
        resolve_stage_surface_landing_transition(); zero_velocity_acceleration();
        if (advance_frame_and_dispatch()) {
            if (input_vertical == 0) { set_action_and_finalize(0); return; }
            set_action_and_finalize(2); return;
        }
        return;
    }

    case 197: {
        if ((sequence_index == 0) || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if ((sequence_index == 1) && sequence_time >= 40) {
            zero_velocity_acceleration(); select_sequence(2); return;
        }
        if (advance_frame_and_dispatch()) {
            if (fighter_category == 2) {
                set_action_and_finalize(700); melee_invulnerable_time = 3; bullet_invulnerable_time = 3;
                return;
            }
            set_action_and_finalize(0);
            if (input_vertical > 0) set_action_and_finalize(1);
        }
        if (sequence_index == 2 && frame_index == 3 && frame_timer == 0) {
            if (position_x > opponent->position_x) facing = -1;
            if (position_x < opponent->position_x) facing = 1;
        }
        if (sequence_entry(1)) velocity_x = 14.5f;
        return;
    }

    case 198: {
        if ((sequence_index == 0) || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if ((sequence_index == 1) && sequence_time >= 40) {
            zero_velocity_acceleration(); select_sequence(2); return;
        }
        if (advance_frame_and_dispatch()) {
            if (fighter_category == 2) {
                set_action_and_finalize(700); melee_invulnerable_time = 3; bullet_invulnerable_time = 3;
                return;
            }
            set_action_and_finalize(0);
            if (input_vertical > 0) set_action_and_finalize(1);
        }
        if (sequence_index == 2 && frame_index == 3 && frame_timer == 0) {
            if (position_x > opponent->position_x) facing = -1;
            if (position_x < opponent->position_x) facing = 1;
        }
        if (sequence_entry(1)) velocity_x = -14.5f;
        return;
    }

    case 199: {
        resolve_stage_surface_landing_transition();

        if (advance_frame_and_dispatch()) {
            if (fighter_category == 2) {
                set_action_and_finalize(700); melee_invulnerable_time = 3; bullet_invulnerable_time = 3;
                return;
            }
            set_action_and_finalize(0);
            if (input_vertical > 0) set_action_and_finalize(1);
        }
        if (sequence_index == 0 && frame_index == 5 && frame_timer == 0) {
            if (position_x > opponent->position_x) facing = -1;
            if (position_x < opponent->position_x) facing = 1;
        }

        return;
    }

    case 200: {
        if (word_7b0 > 0) melee_invulnerable_time = 2;
        resolve_stage_surface_landing_transition(); landing_slide = 1;

        advance_frame_and_dispatch();
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0) opening_periodic_effect(false);
            if (input_vertical < 0) {
                if (signed_facing() * input_horizontal > 0) { set_action_and_finalize(212); return; }
                set_action_and_finalize(211); return;
            }
            ++work_short_0;
            if ((signed_facing() * input_horizontal <= 0 && work_short_0 > (1)) || work_short_0 > 45) {
                set_action_and_finalize(204); return;
            }
        }
        if (sequence_index == 0 && frame_index == 2 && frame_timer == 0) {
            velocity_x = 8.5f;
            opening_effect_pair(false, true, 80.0);
        }
        return;
    }

    case 201: {
        if (word_7b0 > 0 && sequence_index < 3) melee_invulnerable_time = 2;
        if (sequence_index == 0 || sequence_index == 3) resolve_stage_surface_landing_transition();
        if (sequence_index == 3) {
            velocity_x = static_cast<float>(velocity_x + 1.0);
            if (velocity_x > 0.0f) velocity_x = 0.0f;
        }
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) && sequence_time % 5 == 0) opening_periodic_effect(true);
        if (sequence_index < 3) {
            velocity_y = (velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f; position_y = stage_surface_height_at_x(this); select_sequence(3); return;
            }
        }
        if (advance_frame_and_dispatch()) { set_action_and_finalize(0); velocity_x = 0.0f; return; }
        if (sequence_entry(1)) {
            ++work_short_0; velocity_x = -8.5f; velocity_y = 4.0f;
            acceleration_y = 0.5f;
            opening_effect_pair(true, false, 80.0);
        }
        return;
    }

    case 202: {
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration(); position_y = stage_surface_height_at_x(this); set_action_and_finalize(10); return;
        }
        if (word_7b0 > 0) melee_invulnerable_time = 2;
        if ((sequence_index == 1 || sequence_index == 2)
            && sequence_time % 5 == 0) opening_periodic_effect(false);
        advance_frame_and_dispatch();
        if (sequence_index == 0 && middle_frame(2)) {
            work_short_0 = 0;
            velocity_x = 9.0f;
            velocity_y = 3.0f;
            acceleration_y = 0.35f;
            opening_effect_pair(false, true,
                110.0);
        }
        if (sequence_entry(2)) face_opponent_and_flip_horizontal_velocity();
        return;
    }

    case 203: {
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration(); position_y = stage_surface_height_at_x(this); set_action_and_finalize(10); return;
        }
        if (word_7b0 > 0) melee_invulnerable_time = 2;
        if (((sequence_index < 3))
            && sequence_time % 5 == 0) opening_periodic_effect(true);
        advance_frame_and_dispatch();
        if (sequence_index == 0 && middle_frame(2)) {
            velocity_x = -9.0f;
            velocity_y = 3.0f;
            acceleration_y = 0.35f;
            opening_effect_pair(true, false,
                120.0);
        }
        if (sequence_entry(2)) face_opponent_and_flip_horizontal_velocity();
        return;
    }

    case 204: {
        resolve_stage_surface_landing_transition();
        velocity_x = static_cast<float>(velocity_x - static_cast<double>(0.35f));
        if (velocity_x < 0.0f) { velocity_x = 0.0f; landing_slide = 0; }
        if (advance_frame_and_dispatch()) { set_action_and_finalize(0); landing_slide = 0; }
        return;
    }

    case 208: {
        if (sequence_index == 0) resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) { set_action_and_finalize(10); restore_surface_motion(); return; }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f) {
            if (word_7b0 > 0) melee_invulnerable_time = 2;
            graze_time = 2;
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f) velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f) select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_entry(1)) {
            velocity_x = 0.0f;
            velocity_y = 18.5f;
            acceleration_y = 0.5f; landing_slide = 0;
            emit_fighter_effect_433cc0(63, position_x, position_y, facing, 1);
        }
        return;
    }

    case 209: {
        if (sequence_index == 0) resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) { set_action_and_finalize(10); restore_surface_motion(); return; }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f) {
            if (word_7b0 > 0) melee_invulnerable_time = 2;
            graze_time = 2;
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f) velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f) select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_entry(1)) {
            velocity_x = 7.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.5f; landing_slide = 0;
            emit_fighter_effect_433cc0(63, position_x, position_y, facing, 1);
        }
        return;
    }

    case 210: {
        if (sequence_index == 0) resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) { set_action_and_finalize(10); restore_surface_motion(); return; }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f) {
            if (word_7b0 > 0) melee_invulnerable_time = 2;
            graze_time = 2;
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f) velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f) select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_entry(1)) {
            velocity_x = ((-7.0f));
            velocity_y = 15.0f;
            acceleration_y = 0.5f; landing_slide = 0;
            emit_fighter_effect_433cc0(63, position_x, position_y, facing, 1);
        }
        return;
    }

    case 211: {
        if (sequence_index == 0) resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) { set_action_and_finalize(10); restore_surface_motion(); return; }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f) {
            if (word_7b0 > 0) melee_invulnerable_time = 2;
            graze_time = 2;
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f) velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f) select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_entry(1)) {
            velocity_x = (((2.0f)));
            velocity_y = 17.5f;
            acceleration_y = 0.5f; landing_slide = 0;
            emit_fighter_effect_433cc0(63, position_x, position_y, facing, 1);
        }
        return;
    }

    case 212: {
        if (sequence_index == 0) resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) { set_action_and_finalize(10); restore_surface_motion(); return; }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f) {
            if (word_7b0 > 0) melee_invulnerable_time = 2;
            graze_time = 2;
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f) velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f) select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_entry(1)) {
            velocity_x = (((8.0f)));
            velocity_y = 15.0f;
            acceleration_y = 0.5f; landing_slide = 0;
            emit_fighter_effect_433cc0(63, position_x, position_y, facing, 1);
        }
        return;
    }

    case 214: {
        if (advance_frame_and_dispatch()) { set_action_and_finalize(9); return; }
        if (sequence_entry(1)) {
            dispatch_indexed_event_member(31);
            if (work_float_1 >= 135.0f || work_float_1 <= -135.0f) { select_sequence(6); return; }
            if (work_float_1 > 45.0f || work_float_1 < -45.0f) { select_sequence(4); return; }
        }
        if (sequence_entry(9)) select_sequence(5);
        if (sequence_entry(10)) { set_action_and_finalize(9); return; }
        if (sequence_entry(11)) { set_action_and_finalize(9); return; }
        if (input_vertical > 0) {
            if (signed_facing() * input_horizontal > 0) work_short_1 = -45;
            else if (signed_facing() * input_horizontal < 0) work_short_1 = -135;
            else work_short_1 = -90;
        } else if (input_vertical < 0) {
            if (signed_facing() * input_horizontal > 0) work_short_1 = 45;
            else if (signed_facing() * input_horizontal < 0) work_short_1 = 135;
            else work_short_1 = 90;
        } else {
            if (signed_facing() * input_horizontal > 0) work_short_1 = 0;
            else if (signed_facing() * input_horizontal < 0) work_short_1 = 180;
        }
        if (sequence_index == 9 || sequence_index == 10 || sequence_index == 11)
            velocity_y -= acceleration_y;
        else if (word_7b0 > 0) melee_invulnerable_time = 2;
        if (sequence_index > 0 && sequence_index < 9) {
            ++work_short_3;
            work_short_2 = static_cast<short>(work_short_1 - static_cast<short>(static_cast<int>(work_float_1)));
            if (work_short_2 > 180) work_short_2 -= 360;
            if (work_short_2 < -180) work_short_2 += 360;
            if (work_float_1 > 180.0f) work_float_1 = static_cast<float>(work_float_1 - 360.0);
            if (work_float_1 < -180.0f) work_float_1 = static_cast<float>(work_float_1 + 360.0);
            if (work_short_2 > 0) {
                if (weather == 0) work_float_1 = static_cast<float>(work_float_1 + 3.0);
                else work_float_1 = static_cast<float>(work_float_1 + 2.5);
            }
            if (work_short_2 < 0) {
                if (weather == 0) work_float_1 = static_cast<float>(work_float_1 - 3.0);
                else work_float_1 = static_cast<float>(work_float_1 - 2.5);
            }
            velocity_x = static_cast<float>(lookup_orientation_cosine_quantized_abs(work_float_1) * work_float_0);
            velocity_y = static_cast<float>(lookup_orientation_sine_quantized_abs(work_float_1) * work_float_0);
            if (position_y > 680.0f && velocity_y > 0.0f) velocity_y = 0.0f;
            if (weather == 0) consume_spirit(4, 1);
            else consume_spirit(8, 1);
            if ((sequence_index == 1 || sequence_index == 2) && (work_float_1 > 60.0 || work_float_1 < -60.0)) { select_sequence(3); return; }
            if (sequence_index == 4 || sequence_index == 5) {
                if (work_float_1 <= 45.0f && work_float_1 >= -45.0f) { select_sequence(1); return; }
                if (work_float_1 >= 135.0f || work_float_1 <= -135.0f) { select_sequence(6); return; }
            }
            if ((sequence_index == 6 || sequence_index == 7) && work_float_1 < 120.0 && work_float_1 > -120.0) { select_sequence(8); return; }
            if ((input_d == 0 && work_short_3 > 10) || spirit <= 0) {
                if ((input_d == 0 && work_short_3 > 10) || spirit <= 0) {
                    if (sequence_index == 1 || sequence_index == 2) { opening_face_and_select_exit(9); }
                    if (sequence_index == 3) {
                        work_short_0 = frame_index;
                        opening_face_and_select_exit_frame(9);
                    }
                    if (sequence_index == 4 || sequence_index == 5) { opening_face_and_select_exit(10); }
                    if (sequence_index == 6 || sequence_index == 7) { opening_face_and_select_exit(11); }
                    if (sequence_index == 8) {
                        work_short_0 = frame_index;
                        if (facing == 1) {
                            if (position_x > opponent->position_x) {
                                facing = -1;
                                velocity_x = -velocity_x;
                                select_sequence(11); set_sequence_frame(work_short_0); return;
                            } else {
                                select_sequence(11); set_sequence_frame(work_short_0); return;
                            }
                        } else {
                            if (position_x < opponent->position_x) {
                                facing = reverse_facing();
                                velocity_x = -velocity_x;
                                select_sequence(11); set_sequence_frame(work_short_0); return;
                            } else {
                                select_sequence(11); set_sequence_frame(work_short_0); return;
                            }
                        }
                    }
                    return;
                }
            }
        }
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this); velocity_y = 0.0f; acceleration_y = 0.0f;
            if (sequence_index < 9) {
                reinterpret_cast<IkuActionScratchView *>(reinterpret_cast<unsigned char *>(this) + 4)->reset_fighter_action_scratch();
                set_action_and_finalize(215);
            } else {
                set_action_and_finalize(10); zero_velocity_acceleration();
            }
        }
        return;
    }

    case 215: {
        resolve_stage_surface_landing_transition(); opening_brake(0.75, false); advance_or_action(0); return;
    }

    case 220: {
        if (sequence_index == 0) resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) { set_action_and_finalize(10); { restore_surface_motion(); return; } }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f) {
            if (word_7b0 > 0) melee_invulnerable_time = 2;
            graze_time = 2;
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f) velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f) select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_entry(1)) {
            velocity_x = 0.0f;
            velocity_y = 18.5f;
            acceleration_y = 0.5f; landing_slide = 0;
            emit_fighter_effect_433cc0(63, position_x, position_y, facing, 1);
        }
        return;
    }

    case 221: {
        if (sequence_index == 0) resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) { set_action_and_finalize(10); restore_surface_motion(); return; }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f) {
            if (word_7b0 > 0) melee_invulnerable_time = 2;
            graze_time = 2;
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f) velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f) select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_entry(1)) {
            velocity_x = 7.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.5f; landing_slide = 0;
            emit_fighter_effect_433cc0(63, position_x, position_y, facing, 1);
        }
        return;
    }

    case 222: {
        if (sequence_index == 0) resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) { set_action_and_finalize(10); restore_surface_motion(); return; }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f) {
            if (word_7b0 > 0) melee_invulnerable_time = 2;
            graze_time = 2;
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f) velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f) select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_entry(1)) {
            velocity_x = ((-7.0f));
            velocity_y = 15.0f;
            acceleration_y = 0.5f; landing_slide = 0;
            emit_fighter_effect_433cc0(63, position_x, position_y, facing, 1);
        }
        return;
    }

    case 223: {
        resolve_stage_surface_landing_transition(); landing_slide = 1;
        if (word_7b0 > 0) melee_invulnerable_time = 2;
        advance_frame_and_dispatch();
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0) opening_periodic_effect(false);

            ++work_short_0;
            if ((signed_facing() * input_horizontal <= 0 && work_short_0 > (11)) || work_short_0 > 45) {
                set_action_and_finalize(204); return;
            }
        }
        if (sequence_index == 0 && frame_index == 2 && frame_timer == 0) {
            velocity_x = 4.25f;
            opening_effect_pair(false, true, 80.0);
        }
        return;
    }

    case 224: {
        if (word_7b0 > 0 && sequence_index < 3) melee_invulnerable_time = 2;
        if (sequence_index == 0 || sequence_index == 3) resolve_stage_surface_landing_transition();
        if (sequence_index == 3) {
            velocity_x = static_cast<float>(velocity_x + 1.0);
            if (velocity_x > 0.0f) velocity_x = 0.0f;
        }
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) && sequence_time % 5 == 0) opening_periodic_effect(true);
        if (sequence_index == 1 || sequence_index == 2) {
            velocity_y -= 0.5;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f; position_y = stage_surface_height_at_x(this); select_sequence(3); return;
            }
        }
        if (advance_frame_and_dispatch()) { set_action_and_finalize(0); velocity_x = 0.0f; return; }
        if (sequence_entry(1)) {
            ++work_short_0; velocity_x = -8.5f; velocity_y = 4.0f;

            opening_effect_pair(true, false, 80.0);
        }
        return;
    }

    case 225: {
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration(); position_y = stage_surface_height_at_x(this); set_action_and_finalize(10); return;
        }
        if (word_7b0 > 0) melee_invulnerable_time = 2;
        if ((((frame_index <= 7)))
            && sequence_time % 5 == 0) opening_periodic_effect(true);
        if (advance_frame_and_dispatch()) { set_action_and_finalize(9);  }
        if (sequence_entry(1)) {
            velocity_x = -7.5f;
            velocity_y = 3.5f;
            acceleration_y = 0.45f;
            opening_effect_pair(true, false,
                120.0);
        }

        return;
    }

    case 226: {
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration(); position_y = stage_surface_height_at_x(this); set_action_and_finalize(10); return;
        }
        if (word_7b0 > 0) melee_invulnerable_time = 2;
        if ((((sequence_index == 2)))
            && sequence_time % 5 == 0) opening_periodic_effect(false);
        if (advance_frame_and_dispatch()) { set_action_and_finalize(9); return; }
        if (sequence_entry(1)) {
            work_short_0 = 0;
            velocity_x = 9.0f;
            velocity_y = 3.0f;
            acceleration_y = 0.35f;
            opening_effect_pair(false, true,
                110.0);
        }
        if (sequence_entry(2)) face_opponent_and_flip_horizontal_velocity();
        return;
    }

    case 300: {
        {
            resolve_stage_surface_landing_transition();

            if (try_dispatch_directional_action_208_210(0)) return;
            {
                bool braking = (landing_slide != 0);
                if (braking) {
                    velocity_x = static_cast<float>(velocity_x -
                        (0.5));
                    if (velocity_x < 0.0f) {
                        velocity_x = 0.0f;
                        landing_slide = 0;
                    }
                }
            }

            advance_or_action(0);
            if (middle_frame(4)) {
                float payload[3] = {0.0f, 0.0f, 6.0f};
                spawn_middle(899, 96, 129.0, payload);
                dispatch_indexed_event_member(27);
                landing_slide = 0;
            }

            return;
        }
    }

    case 301: {
        {
            resolve_stage_surface_landing_transition();

            if (try_dispatch_directional_action_208_210(0)) return;
            {
                bool braking = (landing_slide != 0);
                if (braking) {
                    velocity_x = static_cast<float>(velocity_x -
                        (0.5));
                    if (velocity_x < 0.0f) {
                        velocity_x = 0.0f;
                        landing_slide = 0;
                    }
                }
                if (frame_index > 4) middle_decelerate(1.5);
            }

            advance_or_action(0);

            {
                if (middle_frame(3)) velocity_x = 10.0f;
                if (middle_frame(4)) { middle_ring(815, 155, 25.0f, false); dispatch_indexed_event_member(28); landing_slide = 0; }
            }

            return;
        }
    }

    case 302: {
        {
            resolve_stage_surface_landing_transition();

            if (try_dispatch_directional_action_208_210(1)) return;

            {
                if (input_a == 0) work_flag_0 = 0;
                if (sequence_index == 0) {
                    if (velocity_x > 0.0f) velocity_x -= 0.5;
                    if (velocity_x < 0.0f) velocity_x = 0.0f;
                }
                if (sequence_index == 1) {
                    if (velocity_x > 0.0f) velocity_x -= 1.0;
                    if (velocity_x < 0.0f) velocity_x = 0.0f;
                }
            }

            advance_or_action(0);

            {
                if (sequence_entry(1)) { set_action_and_finalize(0); return; }
                if (sequence_index == 0) {
                    if (middle_frame(5)) {
                        if (work_flag_0) {
                            next_sequence_block();
                            emit_fighter_effect_433cc0(62, position_x, static_cast<float>(position_y + 150.0), facing, 1);
                            return;
                        }
                        velocity_x = 11.0f;
                    }
                    if (middle_frame(6)) { dispatch_indexed_event_member(29); middle_ring(815, 125, 25.0f, false); }
                }
                if (sequence_index == 1) {
                    if (middle_frame(1)) velocity_x = 20.0f;
                    if (middle_frame(2)) { dispatch_indexed_event_member(29); middle_ring(815, 125, 25.0f, false); }
                }
            }

            return;
        }
    }

    case 303: {
        {
            resolve_stage_surface_landing_transition();

            if (try_dispatch_directional_action_208_210(0)) return;
            {
                bool braking = (static_cast<signed char>(landing_slide) > 0);
                if (braking) {
                    velocity_x = static_cast<float>(velocity_x -
                        (static_cast<double>(0.6f)));
                    if (velocity_x < 0.0f) {
                        velocity_x = 0.0f;
                        landing_slide = 0;
                    }
                }
            }

            advance_or_action(2);

            if (middle_frame(5)) dispatch_indexed_event_member(28);

            return;
        }
    }

    case 304: {
        {
            resolve_stage_surface_landing_transition();

            if (try_dispatch_directional_action_208_210(1)) return;

            { if (input_a == 0) work_flag_0 = 0; middle_decelerate(0.5); }

            advance_or_action(2);

            {
                if (sequence_entry(1)) { set_action_and_finalize(2); return; }
                if (sequence_index == 0) {
                    if (middle_frame(3) && work_flag_0 == 1) {
                        next_sequence_block();
                        emit_fighter_effect_433cc0(62, static_cast<float>(signed_facing() * 11) + position_x,
                            static_cast<float>(position_y + 88.0), facing, 1);
                        return;
                    }
                    if (middle_frame(4)) { velocity_x = 15.0f; dispatch_indexed_event_member(29); }
                    if (middle_frame(5)) velocity_x = 7.5f;
                }
                if (sequence_index == 1) {
                    if (middle_frame(2)) { velocity_x = 25.0f; dispatch_indexed_event_member(29); }
                    if (middle_frame(3)) { velocity_x = 10.0f; middle_ring(815, 155, 25.0f, false); }
                }
            }

            return;
        }
    }

    case 305: {
        {
            resolve_stage_surface_landing_transition();

            if (try_dispatch_directional_action_208_210(1)) return;

            if (frame_index >= 4) middle_decelerate(0.5);

            advance_or_action(0);

            if (middle_frame(4)) dispatch_indexed_event_member(29);

            return;
        }
    }

    case 306: {
        {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action_and_finalize(10);
                {
                    position_y = stage_surface_height_at_x(this);
                    acceleration_y = 0.0f;
                    velocity_y = 0.0f;
                }
                return;
            }

            advance_or_action(9);
            if ((sequence_index == 0) && frame_index == 4 && frame_timer == 0) dispatch_indexed_event_member(28);

            return;
        }
    }

    case 307: {
        {
            if (input_a == 0) work_flag_0 = 0;
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action_and_finalize(10);
                { restore_surface_motion(); return; }
            }

            advance_or_action(9);

            {
                if (sequence_entry(1)) { set_action_and_finalize(9); return; }
                if (sequence_index == 0) {
                    if (middle_frame(2)) { velocity_x = 3.0f; velocity_y = 5.0f; acceleration_y = 0.3f; }
                    if (middle_frame(4)) dispatch_indexed_event_member(29);
                    if (middle_frame(7)) acceleration_y = 0.6f;
                }
            }

            return;
        }
    }

    case 308: {
        {
            if (input_a == 0) work_flag_0 = 0;
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action_and_finalize(10);
                { restore_surface_motion(); return; }
            }

            advance_or_action(9);

            {
                if (sequence_entry(1)) { set_action_and_finalize(9); return; }
                if (sequence_index == 0) {
                    if (middle_frame(4)) dispatch_indexed_event_member(29);
                    if (middle_frame(7)) acceleration_y = 0.6f;
                }
            }

            return;
        }
    }

    case 309: {
        {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action_and_finalize(10);
                { restore_surface_motion(); return; }
            }
            if (sequence_index == 1) {
                velocity_x = static_cast<float>(work_float_0 * static_cast<double>(0.3f));
                velocity_y = work_float_0;
                work_float_0 = static_cast<float>(work_float_0 - 1.0);
                if (work_float_0 <= 4.0f) work_float_0 = 4.0f;
                if (static_cast<signed char>(remaining_hits) > 0 && collision_result != 0) {
                    if (++work_short_0 >= 4) { collision_result = 0; work_short_0 = 0; }
                }
                if (sequence_time >= 15) { next_sequence_block(); acceleration_y = 0.6f; return; }
            }
            advance_or_action(9);

            if (sequence_entry(1)) {
                work_float_0 = 15.0f; acceleration_y = 0.0f; dispatch_indexed_event_member(29);
            }
            return;
        }
    }

    case 310: {
        if (collision_result != 0 && ++work_short_0 > 5) { collision_result = 0; work_short_0 = 0; }
        if (sequence_index == 1) {
            if (sequence_time == 0) velocity_x = 15.0f;
            if (sequence_time % 8 == 0) dispatch_indexed_event_member(27);
            // The second increment in sequence1 is distinct and intentional.
            if (collision_result != 0 && ++work_short_0 > 5) { collision_result = 0; work_short_0 = 0; }
            if (sequence_time > 30) { next_sequence_block(); velocity_y = 6.0f; velocity_x = static_cast<float>(velocity_x * 0.5); }
        }
        if (sequence_index == 2) {
            velocity_y -= acceleration_y;
            double projected_y = static_cast<double>(velocity_y) + position_y;
            float surface = stage_surface_height_at_x(this);
            if (projected_y <= surface && velocity_y < 0.0f) {
                velocity_y = 0.0f; position_y = stage_surface_height_at_x(this); set_action_and_finalize(9); return;
            }
        }
        advance_or_action(9);
        return;
    }

    case 320: {
        {
            resolve_stage_surface_landing_transition();

            if (try_dispatch_directional_action_208_210(0)) return;

            if (frame_index > 1) middle_decelerate(2.0);

            advance_or_action(0);

            if (middle_frame(5)) { dispatch_indexed_event_member(28); landing_slide = 0; }

            return;
        }
    }

    case 321: {
        {
            resolve_stage_surface_landing_transition();

            if (try_dispatch_directional_action_208_210(0)) return;

            if (frame_index > 3) middle_decelerate(0.5);

            advance_or_action(0);

            if (middle_frame(5)) { dispatch_indexed_event_member(28); landing_slide = 0; }
            if (middle_frame(10)) { dispatch_indexed_event_member(29); collision_result = 0; remaining_hits = 1; }

            return;
        }
    }

    case 322: {
        {
            resolve_stage_surface_landing_transition();

            if (try_dispatch_directional_action_208_210(1)) return;

            if (frame_index > 5) middle_decelerate(3.0);
            advance_or_action(0);

            {
                if (middle_frame(5)) { dispatch_indexed_event_member(29); velocity_x = 15.0f; landing_slide = 0; }
                if (middle_frame(6)) { float payload[3] = {0.0f, 0.0f, 5.0f}; spawn_middle(899, 166, 137.0, payload); }
                if (middle_frame(7)) velocity_x = 0.0f;
            }
            return;
        }
    }

    case 400: {
        resolve_stage_surface_landing_transition();
        if (input_b == 0) work_flag_0 = 0;
        advance_or_action(0);
        if (sequence_entry(1)) { set_action_and_finalize(0); return; }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 4 && work_flag_0) {
                emit_fighter_effect_433cc0(62, position_x - static_cast<float>(signed_facing() * 30), static_cast<float>(position_y + 112.0), facing, 1);
                next_sequence_block();
            }
            if (middle_frame(7)) {
                dispatch_character_wave_handle(0);
                middle_cost(45, 30);
                collision_result = 1;
                middle_fan800(60, 132.0, 40.0, 20, 100);
            }
        }
        if (sequence_index == 1) {
            if (middle_frame(4)) {
                middle_cost(45, 50);
                collision_result = 1;
                dispatch_character_wave_handle(0);
                middle_fan800(60, 132.0, 60.0, 15, 135);
            }
        }
        return;
    }

    case 401: {
        resolve_stage_surface_landing_transition();
        if (input_b == 0) work_flag_0 = 0;
        advance_or_action(0);
        if (sequence_entry(1)) { set_action_and_finalize(0); return; }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 4 && work_flag_0) {
                emit_fighter_effect_433cc0(62, position_x - static_cast<float>(signed_facing() * 30), static_cast<float>(position_y + 112.0), facing, 1);
                next_sequence_block();
            }
            if (middle_frame(7)) {
                middle_cost(45, 30);
                collision_result = 1;
                dispatch_character_wave_handle(0);
                middle_fan800(60, 132.0, 40.0, 20, 100);
            }
        }
        if (sequence_index == 1) {
            if (middle_frame(4)) {
                middle_cost(45, 50);
                collision_result = 1;
                dispatch_character_wave_handle(0);
                middle_fan800(60, 132.0, 60.0, 15, 135);
            }
        }
        return;
    }

    case 402: {
        resolve_stage_surface_landing_transition();
        if (input_b == 0) work_flag_0 = 0;
        advance_or_action(2);
        if (sequence_entry(1)) { set_action_and_finalize(2); return; }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 4 && work_flag_0) {
                emit_fighter_effect_433cc0(62, position_x - static_cast<float>(signed_facing() * 30), static_cast<float>(position_y + 70.0), facing, 1);
                next_sequence_block();
            }
            if (middle_frame(7)) {
                middle_cost(45, 30);
                collision_result = 1;
                dispatch_character_wave_handle(0);
                middle_fan800(55, 85.0, 12.0, 12, 36);
            }
        }
        if (sequence_index == 1) {
            if (middle_frame(4)) {
                middle_cost(45, 50);
                collision_result = 1;
                dispatch_character_wave_handle(0);
                middle_fan800(55, 85.0, 10.0, 10, 50);
            }
        }
        return;
    }

    case 404: {
        if (sequence_index == 2) resolve_stage_surface_landing_transition();
        if (input_b == 0) work_flag_0 = 0;
        velocity_y -= acceleration_y;
        if (sequence_index < 2 && static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            select_sequence(2);
            restore_surface_motion();
            return;
        }
        advance_or_action(0);
        if (sequence_entry(1)) { set_action_and_finalize(9); return; }
        if (sequence_entry(2)) { set_action_and_finalize(9); return; }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 4 && work_flag_0) {
                emit_fighter_effect_433cc0(62, position_x - static_cast<float>(signed_facing() * 30), static_cast<float>(position_y + 135.0), facing, 1);
                next_sequence_block();
            }
            if (middle_frame(7)) {
                middle_cost(45, 30);
                collision_result = 1;
                dispatch_character_wave_handle(0);
                middle_fan800(52, 150.0, 40.0, 20, 100);
            }
            if (frame_timer == 0) { if (frame_index == 14) acceleration_y = 0.5f; }
        }
        if (sequence_index == 1) {
            if (middle_frame(4)) {
                middle_cost(45, 50);
                collision_result = 1;
                dispatch_character_wave_handle(0);
                middle_fan800(52, 150.0, 60.0, 15, 135);
            }
            if (middle_frame(11)) acceleration_y = 0.5f;
        }
        return;
    }

    case 406: {
        if (sequence_index == 2) resolve_stage_surface_landing_transition();
        if (input_b == 0) work_flag_0 = 0;
        velocity_y -= acceleration_y;
        if (sequence_index < 2 && static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            select_sequence(2);
            restore_surface_motion();
            return;
        }
        advance_or_action(0);
        if (sequence_entry(1)) { set_action_and_finalize(9); return; }
        if (sequence_entry(2)) { set_action_and_finalize(9); return; }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 4 && work_flag_0) {
                emit_fighter_effect_433cc0(62, position_x - static_cast<float>(signed_facing() * 30), static_cast<float>(position_y + 135.0), facing, 1);
                next_sequence_block();
            }
            if (middle_frame(7)) {
                dispatch_character_wave_handle(0);
                middle_cost(45, 30);
                collision_result = 1;
                middle_fan800(52, 150.0, 40.0, 20, 100);
            }
            if (frame_timer == 0) { if (frame_index == 14) acceleration_y = 0.5f; }
        }
        if (sequence_index == 1) {
            if (middle_frame(4)) {
                dispatch_character_wave_handle(0);
                middle_cost(45, 50);
                collision_result = 1;
                middle_fan800(52, 150.0, 60.0, 15, 135);
            }
            if (middle_frame(11)) acceleration_y = 0.5f;
        }
        return;
    }

    case 408: {
        resolve_stage_surface_landing_transition();
        if (frame_index >= 7) velocity_x = static_cast<float>(velocity_x - 0.75);
        if (velocity_x < 0.0f) velocity_x = 0.0f;
        advance_or_action(0);
        if (middle_frame(6)) {
            float payload[3] = {0.0f, 0.0f, 4.0f}; spawn_middle(899, 166, 137.0, payload);
            dispatch_indexed_event_member(29); landing_slide = 0;
        }
        return;
    }

    case 409: {
        {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action_and_finalize(10);
                {
                    zero_velocity_acceleration();
                    position_y = stage_surface_height_at_x(this);
                }
                return;
            }

            advance_or_action(9);

            return;
        }
    }

    case 410: {
        {
            resolve_stage_surface_landing_transition();
            if (input_c == 0) work_flag_0 = 0;

            advance_or_action(0);
            if (sequence_entry(1)) {
                set_action_and_finalize(0); return;
            }
            if (sequence_index == 0) {
                if (frame_timer == 0) {
                    if (frame_index == (5) && work_flag_0) {
                        float x = (position_x);
                        emit_fighter_effect_433cc0(62, x,
                            static_cast<float>(position_y + ((160.0))), facing, 1);
                        next_sequence_block();
                    }
                    if (middle_frame(6)) {
                        collision_result = 1;
                        middle_cost(60, 50);

                        dispatch_character_wave_handle(1);
                        {
                            float payload[3] = {(0.0f), 15.0f, 0.0f};
                            spawn_middle(801, (130),
                                ((140.0)), payload);
                        }
                    }
                }
            }
            if (sequence_index == 1) {
                if (middle_frame(2)) {
                    middle_cost(60, 50); collision_result = 1; dispatch_character_wave_handle(1);
                    {
                        float payload[3] = {(0.0f), 22.5f, 0.0f};
                        spawn_middle(801, (130),
                            ((140.0)), payload);
                    }
                }
            }
            return;
        }
    }

    case 411: {
        {
            resolve_stage_surface_landing_transition();
            if (input_c == 0) work_flag_0 = 0;

            advance_or_action(0);
            if (sequence_entry(1)) {
                set_action_and_finalize(0); return;
            }
            if (sequence_index == 0) {
                if (frame_timer == 0) {
                    if (frame_index == (5) && work_flag_0) {
                        float x = (position_x);
                        emit_fighter_effect_433cc0(62, x,
                            static_cast<float>(position_y + ((160.0))), facing, 1);
                        next_sequence_block();
                    }
                    if (middle_frame(6)) {
                        collision_result = 1;
                        middle_cost(60, 50);

                        dispatch_character_wave_handle(1);
                        middle_scatter801(false);
                    }
                }
            }
            if (sequence_index == 1) {
                if (middle_frame(2)) {
                    middle_cost(60, 50); collision_result = 1; dispatch_character_wave_handle(1);
                    middle_scatter801(true);
                }
            }
            return;
        }
    }

    case 412: {
        if ((sequence_index == 0 && frame_index >= 2) || sequence_index == 1) {
            velocity_y -= acceleration_y;
            velocity_x = static_cast<float>(velocity_x - static_cast<double>(0.1f));
            if (velocity_x < 1.0f) velocity_x = 1.0f;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                { zero_velocity_acceleration(); position_y = stage_surface_height_at_x(this); select_sequence(2); return; }
            }
        } else resolve_stage_surface_landing_transition();
        advance_or_action(0);
        if (sequence_index == 0) {
            if (middle_frame(2)) { velocity_x = 6.0f; velocity_y = 6.0f; acceleration_y = 0.2f; }
            if (middle_frame(9)) {
                middle_cost(60, 50); collision_result = 1; dispatch_character_wave_handle(16);
                float payload[3] = {-20.0f, 13.0f, 0.0f}; spawn_middle(802, 75, 168.0, payload);
                middle_ring(802, 0, 15.0f, true, payload);
            }
        }
        return;
    }

    case 414: {
        {
            if (sequence_index == 2) resolve_stage_surface_landing_transition();
            if (input_c == 0) work_flag_0 = 0;
            if (sequence_index < 2) {
                velocity_y -= acceleration_y;
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    select_sequence(2); { restore_surface_motion(); return; }
                }
            }
            advance_or_action(0);
            if (sequence_entry(1)) {
                set_action_and_finalize(9); return;
            }
            if (sequence_entry(2)) {
                set_action_and_finalize(9); return;
            }
            if (sequence_index == 0) {
                if (frame_timer == 0 && frame_index == 5 && work_flag_0) {
                    emit_fighter_effect_433cc0(62, position_x,
                        static_cast<float>(position_y + 155.0), facing, 1);
                    next_sequence_block();
                }
                if (middle_frame(6)) {
                        middle_cost(60, 50);
                        collision_result = 1;
                        dispatch_character_wave_handle(1);
                        {
                            float payload[3] = {0.0f, 15.0f, 0.0f};
                            spawn_middle(801, 130, 145.0, payload);
                        }
                }
                if (middle_frame(9)) acceleration_y = 0.5f;
            }
            if (sequence_index == 1) {
                if (middle_frame(2)) {
                    middle_cost(60, 50); collision_result = 1; dispatch_character_wave_handle(1);
                    {
                        float payload[3] = {(0.0f), 22.5f, 0.0f};
                        spawn_middle(801, (130),
                            ((145.0)), payload);
                    }
                }
                if (middle_frame(5)) acceleration_y = 0.5f;
            }
            return;
        }
    }

    case 415: {
        {
            if (sequence_index == 2) resolve_stage_surface_landing_transition();
            if (input_c == 0) work_flag_0 = 0;
            if (sequence_index < 2) {
                velocity_y -= acceleration_y;
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    select_sequence(2); { restore_surface_motion(); return; }
                }
            }
            advance_or_action(0);
            if (sequence_entry(1)) {
                set_action_and_finalize(9); return;
            }
            if (sequence_entry(2)) {
                set_action_and_finalize(9); return;
            }
            if (sequence_index == 0) {
                if (frame_timer == 0 && frame_index == 5 && work_flag_0) {
                    emit_fighter_effect_433cc0(62, position_x,
                        static_cast<float>(position_y + 155.0), facing, 1);
                    next_sequence_block();
                }
                if (middle_frame(6)) {
                        collision_result = 1;
                        middle_cost(60, 50);

                        dispatch_character_wave_handle(1);
                        middle_scatter801(false);
                }
                if (middle_frame(9)) acceleration_y = 0.5f;
            }
            if (sequence_index == 1) {
                if (middle_frame(2)) {
                    middle_cost(60, 50); collision_result = 1; dispatch_character_wave_handle(1);
                    middle_scatter801(true);
                }
                if (middle_frame(5)) acceleration_y = 0.5f;
            }
            return;
        }
    }

    case 416: {
        {
            if (sequence_index == 2) resolve_stage_surface_landing_transition();
            if (input_c == 0) work_flag_0 = 0;
            if (sequence_index < 2) {
                velocity_y -= acceleration_y;
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    select_sequence(2); { restore_surface_motion(); return; }
                }
            }
            advance_or_action(0);
            if (sequence_entry(1)) {
                set_action_and_finalize(9); return;
            }
            if (sequence_entry(2)) {
                set_action_and_finalize(9); return;
            }
            if (sequence_index == 0) {
                if (frame_timer == 0 && frame_index == 3 && work_flag_0) {
                    emit_fighter_effect_433cc0(62, position_x - static_cast<float>(signed_facing() * 47), static_cast<float>(position_y + 132.0), facing, 1); next_sequence_block(); return;
                }
                if (middle_frame(4)) {
                        middle_cost(60, 50);
                        collision_result = 1;
                        dispatch_character_wave_handle(1);
                        {
                            float payload[3] = {30.0f, 15.0f, 5.0f};
                            spawn_middle(801, 62, 114.0, payload);
                        }
                }
                if (middle_frame(7)) acceleration_y = 0.5f;
            }
            if (sequence_index == 1) {
                if (middle_frame(2)) {
                    middle_cost(60, 50); collision_result = 1; dispatch_character_wave_handle(1);
                    {
                        float payload[3] = {30.0f, 15.0f, 5.0f};
                        spawn_middle(801, 62, 114.0, payload);
                        payload[0] = 50.0f; payload[1] = 15.0f; payload[2] = 5.0f;
                        spawn_middle(801, 62, 114.0, payload);
                    }
                }
                if (middle_frame(6)) acceleration_y = 0.5f;
            }
            return;
        }
    }

    case 417: {
        {
            if (sequence_index == 2) resolve_stage_surface_landing_transition();
            if (input_c == 0) work_flag_0 = 0;
            if (sequence_index < 2) {
                velocity_y -= acceleration_y;
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    select_sequence(2); { restore_surface_motion(); return; }
                }
            }
            advance_or_action(0);
            if (sequence_entry(1)) {
                set_action_and_finalize(9); return;
            }
            if (sequence_entry(2)) {
                set_action_and_finalize(9); return;
            }
            if (sequence_index == 0) {
                if (frame_timer == 0 && frame_index == 3 && work_flag_0) {
                    emit_fighter_effect_433cc0(62, position_x - static_cast<float>(signed_facing() * 47), static_cast<float>(position_y + 132.0), facing, 1); next_sequence_block(); return;
                }
                if (middle_frame(4)) {
                        middle_cost(60, 50);
                        collision_result = 1;
                        dispatch_character_wave_handle(1);
                        {
                            float payload[3] = {50.0f, 15.0f, 5.0f};
                            spawn_middle(801, 46, 106.0, payload);
                        }
                }
                if (middle_frame(7)) acceleration_y = 0.5f;
            }
            if (sequence_index == 1) {
                if (middle_frame(2)) {
                    middle_cost(60, 50); collision_result = 1; dispatch_character_wave_handle(1);
                    {
                        float payload[3] = {50.0f, 15.0f, 5.0f};
                        spawn_middle(801, 46, 106.0, payload);
                        payload[0] = 70.0f; payload[1] = 15.0f; payload[2] = 5.0f;
                        spawn_middle(801, 46, 106.0, payload);
                    }
                }
                if (middle_frame(6)) acceleration_y = 0.5f;
            }
            return;
        }
    }

    case 418: {
        if (sequence_index == 2) resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))) velocity_x = static_cast<float>(velocity_x - 0.5);
        if (velocity_x < 0.0f) velocity_x = 0.0f;
        if (sequence_index < 2) velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            { zero_velocity_acceleration(); position_y = stage_surface_height_at_x(this); select_sequence(2); return; }
        }
        advance_or_action(0);
        if (sequence_index == 0) {
            if (middle_frame(2)) { velocity_x = 7.5f; velocity_y = 5.0f; acceleration_y = 0.3f; }
            if (middle_frame(9)) dispatch_indexed_event_member(29);
        }
        return;
    }

    case 500: {
        resolve_stage_surface_landing_transition(); skill_index = 0;
        if (sequence_index == 0 && frame_index >= 7) {
            velocity_x = static_cast<float>(velocity_x - 0.75);
            if (frame_index <= 11) {
                if (velocity_x < 1.0f) velocity_x = 1.0f;
            } else {
                if (velocity_x < 0.0f) velocity_x = 0.0f;
            }
            if (collision_result != 0) {
                ++work_short_0;
                if (remaining_hits > 0 && work_short_0 >= 5) { work_short_0 = 0; collision_result = 0; }
            }
        }
        advance_or_action(0);
        if (sequence_index == 0) {
            if (middle_frame(8)) spawn_owned_object_via_manager(810,
                static_cast<float>(signed_facing() * 130) + position_x, static_cast<float>(position_y + 125.0), facing, 1, 0, 0);
            if (middle_frame(7)) { charge_card_gauge(50); consume_spirit(200, 120); velocity_x = 10.0f; dispatch_character_wave_handle(10); }
        }
        return;
    }

    case 501: {
        resolve_stage_surface_landing_transition(); skill_index = 0;
        if (sequence_index == 0 && frame_index >= 7) {
            velocity_x = static_cast<float>(velocity_x - 0.75);
            if (frame_index <= 11) {
                if (velocity_x < 1.0f) velocity_x = 1.0f;
            } else {
                if (velocity_x < 0.0f) velocity_x = 0.0f;
            }
            if (collision_result != 0) {
                ++work_short_0;
                if (remaining_hits > 0 && work_short_0 >= 5) { work_short_0 = 0; collision_result = 0; }
            }
        }
        advance_or_action(0);
        if (sequence_index == 0) {
            if (middle_frame(8)) spawn_owned_object_via_manager(810,
                static_cast<float>(signed_facing() * 130) + position_x, static_cast<float>(position_y + 125.0), facing, 1, 0, 0);
            if (middle_frame(7)) { charge_card_gauge(50); consume_spirit(200, 120); velocity_x = 15.0f; dispatch_character_wave_handle(10); }
        }
        return;
    }

    case 505: {
        {
            resolve_stage_surface_landing_transition(); skill_index = 4;
            if (input_b == 0) work_flag_0 = 0;
            advance_or_action(0);
            if (sequence_entry(1)) set_action_and_finalize(0);
            if (sequence_index == 0) {
                if (frame_timer == 0 && frame_index == 7 && work_flag_0 == 1) {
                    next_sequence_block();
                    emit_fighter_effect_433cc0(62, position_x - static_cast<float>(signed_facing() * 41),
                        static_cast<float>(position_y + 192.0), facing, 1); return;
                }
                if (frame_timer == 0 && frame_index == 10) {
                    float payload[3] = {0.0f, 0.0f, 0.0f};
                    spawn_middle(815, 150, 120.0, payload);
                    charge_card_gauge(50); consume_spirit(200, 120);
                    middle_ring(815, 55, 20.0f, false, payload); dispatch_character_wave_handle(19);
                }
            }
            if (sequence_index == 1 && middle_frame(4)) {
                float payload[3] = {0.0f, 0.0f, 1.0f};
                spawn_middle(815, 150, 120.0, payload);
                charge_card_gauge(50); consume_spirit(200, 120);
                middle_ring(815, 55, 20.0f, false, payload); dispatch_character_wave_handle(19);
            }
            return;
        }
    }

    case 506: {
        {
            resolve_stage_surface_landing_transition(); skill_index = 4;
            if (input_c == 0) work_flag_0 = 0;
            advance_or_action(0);
            if (sequence_entry(1)) set_action_and_finalize(0);
            if (sequence_index == 0) {
                if (frame_timer == 0 && frame_index == 7 && work_flag_0 == 1) {
                    next_sequence_block();
                    emit_fighter_effect_433cc0(62, position_x - static_cast<float>(signed_facing() * 41),
                        static_cast<float>(position_y + 192.0), facing, 1); return;
                }
                if (frame_timer == 0 && frame_index == 10) {
                    float payload[3] = {0.0f, 0.0f, 3.0f};
                    spawn_middle(815, 150, 195.0, payload);
                    charge_card_gauge(50); consume_spirit(200, 120);
                    middle_ring(815, 55, 20.0f, false, payload); dispatch_character_wave_handle(19);
                }
            }
            if (sequence_index == 1 && middle_frame(4)) {
                float payload[3] = {0.0f, 0.0f, 4.0f};
                spawn_middle(815, 150, 195.0, payload);
                charge_card_gauge(50); consume_spirit(200, 120);
                middle_ring(815, 55, 20.0f, false, payload); dispatch_character_wave_handle(19);
            }
            return;
        }
    }

    case 520: {
        resolve_stage_surface_landing_transition(); skill_index = 1;
        if (sequence_index == 0) {
            if (middle_frame(3)) consume_spirit(200, 120);
            if (middle_frame(10)) {
                float payload[3];
                middle_ring(815, 55, 25.0f, false, payload);
                payload[0] = 0.0f; payload[1] = 0.0f; payload[2] = 1.0f;
                charge_card_gauge(50);
                spawn_owned_object_via_manager(811, position_x, position_y, facing, -1, payload, 3);
                dispatch_character_wave_handle(11);
            }
        }
        advance_or_action(0);
        return;
    }

    case 521: {
        resolve_stage_surface_landing_transition(); skill_index = 1;
        if (sequence_index == 0) {
            if (middle_frame(3)) consume_spirit(200, 120);
            if (middle_frame(10)) {
                float payload[3];
                middle_ring(815, 55, 25.0f, false, payload); charge_card_gauge(50);
                payload[0] = 0.0f; payload[1] = 0.0f; payload[2] = 1.0f;
                spawn_owned_object_via_manager(811, position_x, position_y, facing, -1, payload, 3);
                dispatch_character_wave_handle(11);
            }
        }
        advance_or_action(0);
        return;
    }

    case 525: {
        resolve_stage_surface_landing_transition(); skill_index = 5; advance_or_action(0);
        if (sequence_index == 0 && middle_frame(9)) {
            float payload[3] = {0.0f, 10.0f, 0.0f}; spawn_middle(816, 90, 105.0, payload);
            charge_card_gauge(50); consume_spirit(200, 120); dispatch_character_wave_handle(16); collision_result = 1;
        }
        return;
    }

    case 526: {
        resolve_stage_surface_landing_transition(); skill_index = 5; advance_or_action(0);
        if (sequence_index == 0 && middle_frame(9)) {
            float payload[3] = {0.0f, 10.0f, 6.0f}; spawn_middle(816, 90, 105.0, payload);
            charge_card_gauge(50); consume_spirit(200, 120); dispatch_character_wave_handle(16); collision_result = 1;
        }
        return;
    }

    case 540: {
        resolve_stage_surface_landing_transition(); skill_index = 2;
        if (input_b == 0) work_flag_0 = 0; advance_or_action(0);
        if (sequence_entry(1)) { set_action_and_finalize(0); return; }
        if (sequence_index == 0) {
            if (frame_index >= 6 && frame_index <= 13 && skill_level_2 >= 4) melee_invulnerable_time = 2;
            if (middle_frame(8)) {
                charge_card_gauge(50); consume_spirit(200, 120);
                float payload[3] = {0.0f, 0.0f, 1.0f};
                spawn_owned_object_via_manager(812, position_x, static_cast<float>((position_y + 320.0) + 1000.0),
                    facing, 1, payload, 3);
            }
            if (middle_frame(12)) {
                collision_result = 1; float payload[3] = {0.0f, 0.0f, 2.0f}; spawn_middle(812, 0, 320.0, payload);
                payload[2] = 3.0f;
                spawn_owned_object_via_manager(812, position_x, static_cast<float>(position_y + 320.0), reverse_facing(), 1, payload, 3);
                dispatch_character_wave_handle(13); work_float_0 = static_cast<float>(random_roll(360));
                for (int angle = 0; angle < 360; angle += 45) {
                    payload[0] = static_cast<float>(angle + 22.5 + work_float_0); payload[1] = 30.0f; payload[2] = 4.0f;
                    if (payload[0] >= 0.0f && payload[0] <= 180.0f)
                        spawn_owned_object_via_manager(812, position_x, position_y, facing, 1, payload, 3);
                    else
                        spawn_owned_object_via_manager(812, position_x, position_y, facing, -1, payload, 3);
                }
            }
        }
        if (sequence_index == 1 && frame_index == 0 && !work_flag_0) {
            select_sequence(0); frame_index = 7;
        }
        return;
    }

    case 541: {
        resolve_stage_surface_landing_transition(); skill_index = 2;
        if (input_c == 0) work_flag_0 = 0; advance_or_action(0);
        if (sequence_entry(1)) { set_action_and_finalize(0); return; }
        if (sequence_index == 0) {
            if (frame_index >= 6 && frame_index <= 13 && skill_level_2 >= 4) melee_invulnerable_time = 2;
            if (middle_frame(8)) {
                charge_card_gauge(50); consume_spirit(200, 120);
                float payload[3] = {0.0f, 0.0f, 1.0f};
                spawn_owned_object_via_manager(812, position_x, static_cast<float>((position_y + 320.0) + 1000.0),
                    facing, 1, payload, 3);
            }
            if (middle_frame(12)) {
                collision_result = 1; float payload[3] = {0.0f, 0.0f, 2.0f}; spawn_middle(812, 0, 320.0, payload);
                payload[2] = 3.0f;
                spawn_owned_object_via_manager(812, position_x, static_cast<float>(position_y + 320.0), reverse_facing(), 1, payload, 3);
                dispatch_character_wave_handle(13); work_float_0 = static_cast<float>(random_roll(360));
                for (int angle = 0; angle < 360; angle += 45) {
                    payload[0] = static_cast<float>(angle + 22.5 + work_float_0); payload[1] = 30.0f; payload[2] = 4.0f;
                    if (payload[0] >= 0.0f && payload[0] <= 180.0f)
                        spawn_owned_object_via_manager(812, position_x, position_y, facing, 1, payload, 3);
                    else
                        spawn_owned_object_via_manager(812, position_x, position_y, facing, -1, payload, 3);
                }
            }
        }
        if (sequence_index == 1 && frame_index == 0 && !work_flag_0) {
            select_sequence(0); frame_index = 7;
        }
        return;
    }

    case 545: {
        resolve_stage_surface_landing_transition(); skill_index = 6; advance_or_action(0);
        if (sequence_entry(1)) { set_action_and_finalize(0); return; }
        if (sequence_index == 0 && middle_frame(12)) {
            charge_card_gauge(50); consume_spirit(200, 120); collision_result = 1;
            float payload[3] = {0.0f, 0.0f, 0.0f}; spawn_middle(817, 0, 320.0, payload);
            payload[2] = 5.0f; spawn_middle(817, 0, 320.0, payload); dispatch_character_wave_handle(17);
        }
        return;
    }

    case 546: {
        resolve_stage_surface_landing_transition(); skill_index = 6; advance_or_action(0);
        if (sequence_entry(1)) { set_action_and_finalize(0); return; }
        if (sequence_index == 0 && middle_frame(12)) {
            charge_card_gauge(50); consume_spirit(200, 120); collision_result = 1;
            float payload[3] = {0.0f, 1.0f, 0.0f}; spawn_middle(817, 0, 320.0, payload);
            payload[2] = 5.0f; spawn_middle(817, 0, 320.0, payload); dispatch_character_wave_handle(17);
        }
        return;
    }

    case 547: {
        if (sequence_index == 2) resolve_stage_surface_landing_transition();
        skill_index = 2;
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            double projected_y = static_cast<double>(velocity_y) + position_y;
            float surface = stage_surface_height_at_x(this);
            if (projected_y <= surface && velocity_y < 0.0f) {
                zero_velocity_acceleration(); select_sequence(2); position_y = stage_surface_height_at_x(this); return;
            }
        }
        if (sequence_index <= 1) if (input_b == 0) work_flag_0 = 0;
        advance_or_action(9);
        if (sequence_entry(1)) { set_action_and_finalize(9); return; }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 8 && work_flag_0 == 1) { next_sequence_block(); return; }
            if (frame_timer == 0 && frame_index == 6) {
                collision_result = 1; dispatch_character_wave_handle(7); velocity_x = -4.0f; velocity_y = 8.0f; acceleration_y = 0.5f;
                spawn_owned_object_via_manager(816, static_cast<float>(signed_facing() * 30) + position_x,
                    static_cast<float>(position_y + 62.0), facing, 1, 0, 0);
                consume_spirit(200, 120); charge_card_gauge(50);
            }
        }
        return;
    }

    case 560: {
        resolve_stage_surface_landing_transition();
        skill_index = 3;
        if (input_b == 0)
            work_flag_0 = 0;

        advance_or_action(0);
        if (sequence_entry(1)) {
            set_action_and_finalize(0);
            return;
        }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 7)
                emit_813_aimed(0);
            if (frame_timer == 0 && frame_index == 8 && work_flag_0) {
                next_sequence_block();
                return;
            }
        }

        return;
    }

    case 561: {
        resolve_stage_surface_landing_transition();
        skill_index = 3;
        if (input_c == 0)
            work_flag_0 = 0;

        advance_or_action(0);
        if (sequence_entry(1)) {
            set_action_and_finalize(0);
            return;
        }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 7)
                emit_813_aimed(((1)));
            if (frame_timer == 0 && frame_index == 8 && work_flag_0) {
                next_sequence_block();
                return;
            }
        }

        return;
    }

    case 562: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        skill_index = 3;
        if (input_b == 0)
            work_flag_0 = 0;
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(2);
                return;
            }
        }
        advance_or_action(0);
        if (sequence_entry(1)) {
            set_action_and_finalize(9);
            return;
        }
        if (sequence_entry(2)) {
            set_action_and_finalize(9);
            return;
        }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 7)
                emit_813_aimed(0);
            if (frame_timer == 0 && frame_index == 8 && work_flag_0) {
                next_sequence_block();
                return;
            }
            if ((frame_timer == 0) && frame_index == 9)
                acceleration_y = 0.5f;
        }
        if ((sequence_index == 1) && frame_timer == 0 && frame_index == 2)
            acceleration_y = 0.5f;
        return;
    }

    case 563: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        skill_index = 3;
        if (input_c == 0)
            work_flag_0 = 0;
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(2);
                return;
            }
        }
        advance_or_action(0);
        if (sequence_entry(1)) {
            set_action_and_finalize(9);
            return;
        }
        if (sequence_entry(2)) {
            set_action_and_finalize(9);
            return;
        }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 7)
                emit_813_aimed(((2)));
            if (frame_timer == 0 && frame_index == 8 && work_flag_0) {
                next_sequence_block();
                return;
            }
            if ((frame_timer == 0) && frame_index == 9)
                acceleration_y = 0.5f;
        }
        if ((sequence_index == 1) && frame_timer == 0 && frame_index == 2)
            acceleration_y = 0.5f;
        return;
    }

    case 565: {
        {
            resolve_stage_surface_landing_transition();
        }

        skill_index = 7;
        if (input_b == 0)
            work_flag_0 = 0;

        if (work_short_0 == 1) {
            if (sequence_index == 0)
                emit_object818_phase(3);
            if (sequence_index == 1)
                emit_object818_phase(4);
        }

        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);

        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0) {
            if (sequence_index == 1) {
                set_action_and_finalize(0);
                return;
            }
        }

        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 5 && work_flag_0) {
                emit_fighter_effect_433cc0(62, position_x, static_cast<float>(position_y + 150.0), facing, 1); next_sequence_block(); return;
            }
            if (frame_timer == 0 && frame_index == 6)
                start_object818_emission(false);
        }

        if (sequence_index == 1) {
            if (frame_timer == 0 && frame_index == 2)
                start_object818_emission(false);
            // The shared 62AEDC tail rechecks the timer after the wave call.
        }
        return;
    }

    case 566: {
        {
            resolve_stage_surface_landing_transition();
        }

        skill_index = 7;
        if (input_c == 0)
            work_flag_0 = 0;

        if (work_short_0 == 1) {
            if (sequence_index == 0)
                emit_object818_phase(3);
            if (sequence_index == 1)
                emit_object818_phase(4);
        }

        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);

        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0) {
            if (sequence_index == 1) {
                set_action_and_finalize(0);
                return;
            }
        }

        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 5 && work_flag_0) {
                emit_fighter_effect_433cc0(62, position_x, static_cast<float>(position_y + 150.0), facing, 1); next_sequence_block(); return;
            }
            if (frame_timer == 0 && frame_index == 6)
                start_object818_emission(true);
        }

        if (sequence_index == 1) {
            if (frame_timer == 0 && frame_index == 2)
                start_object818_emission(true);
            // The shared 62AEDC tail rechecks the timer after the wave call.
        }
        return;
    }

    case 567: {
        if (sequence_index == 2) {
            resolve_stage_surface_landing_transition();
        } else {
            velocity_y = velocity_y - acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(2);
                return;
            }
        }

        skill_index = 7;
        if (input_b == 0)
            work_flag_0 = 0;

        if (work_short_0 == 1) {
            if (sequence_index == 0)
                emit_object818_phase(3);
            if (sequence_index == 1)
                emit_object818_phase(4);
        }

        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);

        if (sequence_entry(1)) {
            set_action_and_finalize(9);
            return;
        }
        if (sequence_entry(2)) {
            set_action_and_finalize(9);
            return;
        }

        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 5 && work_flag_0) {
                emit_fighter_effect_433cc0(62, position_x, static_cast<float>(position_y + 150.0), facing, 1); next_sequence_block(); return;
            }
            if (frame_timer == 0 && frame_index == 6)
                start_object818_emission(false);
            if ((frame_timer == 0) && frame_index == 10)
                acceleration_y = 0.6f;
        }

        if (sequence_index == 1) {
            if (frame_timer == 0 && frame_index == 2)
                start_object818_emission(false);
            // The shared 62AEDC tail rechecks the timer after the wave call.
            if ((frame_timer == 0) && frame_index == 6)
                acceleration_y = 0.6f;
        }
        return;
    }

    case 568: {
        if (sequence_index == 2) {
            resolve_stage_surface_landing_transition();
        } else {
            velocity_y = velocity_y - acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(2);
                return;
            }
        }

        skill_index = 7;
        if (input_c == 0)
            work_flag_0 = 0;

        if (work_short_0 == 1) {
            if (sequence_index == 0)
                emit_object818_phase(3);
            if (sequence_index == 1)
                emit_object818_phase(4);
        }

        if (advance_frame_and_dispatch())
            set_action_and_finalize(0);

        if (sequence_entry(1)) {
            set_action_and_finalize(9);
            return;
        }
        if (sequence_entry(2)) {
            set_action_and_finalize(9);
            return;
        }

        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 5 && work_flag_0) {
                emit_fighter_effect_433cc0(62, position_x, static_cast<float>(position_y + 150.0), facing, 1); next_sequence_block(); return;
            }
            if (frame_timer == 0 && frame_index == 6)
                start_object818_emission(true);
            if ((frame_timer == 0) && frame_index == 10)
                acceleration_y = 0.6f;
        }

        if (sequence_index == 1) {
            if (frame_timer == 0 && frame_index == 2)
                start_object818_emission(true);
            // The shared 62AEDC tail rechecks the timer after the wave call.
            if ((frame_timer == 0) && frame_index == 6)
                acceleration_y = 0.6f;
        }
        return;
    }

    case 570: {
        resolve_stage_surface_landing_transition();
        skill_index = 11;

        advance_or_action(0);

        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 7)
                emit_823(false, false);
        }
        return;
    }

    case 571: {
        resolve_stage_surface_landing_transition();
        skill_index = 11;

        advance_or_action(0);

        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 7)
                emit_823(true, false);
        }
        return;
    }

    case 572: {
        if (sequence_index == 1)
            resolve_stage_surface_landing_transition();
        skill_index = 11;
        if (sequence_index < 1) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(1);
                return;
            }
        }
        advance_or_action(0);
        if (sequence_entry(1)) {
            set_action_and_finalize(9);
            return;
        }
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 7)
                emit_823(false, false);
            if ((frame_timer == 0) && frame_index == 9)
                acceleration_y = 0.5f;
        }
        return;
    }

    case 573: {
        if (sequence_index == 1)
            resolve_stage_surface_landing_transition();
        skill_index = 11;
        if (sequence_index < 1) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(1);
                return;
            }
        }
        advance_or_action(0);
        if (sequence_entry(1)) {
            set_action_and_finalize(9);
            return;
        }
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 7)
                emit_823(true, true);
            if ((frame_timer == 0) && frame_index == 9)
                acceleration_y = 0.5f;
        }
        return;
    }

    case 599: {
        if (work_short_0 > 0 && frame_index < 7 && work_short_0 < 12) {
            work_short_2 = static_cast<short>(mt19937_next_u32() % 35U);
            float payload[3];
            payload[0] = static_cast<float>(-20 - work_short_2);
            payload[1] = static_cast<float>(static_cast<short>(mt19937_next_u32() % 5U + 10U));
            payload[2] = 0.0f;
            spawn_owned_object_via_manager(807,
                static_cast<float>((work_short_0 + 1) * signed_facing() * 20) + position_x,
                position_y, facing, 1, payload, 3);
            payload[0] = static_cast<float>(mt19937_next_u32() % 360U);
            payload[1] = 0.0f;
            payload[2] = 1.0f;
            spawn_owned_object_via_manager(801,
                static_cast<float>((work_short_0 + 1) * signed_facing() * 20) + position_x,
                position_y, facing, 1, payload, 3);
            if (work_short_0 == 1) {
                dispatch_character_wave_handle(0);
                consume_spirit(200, 120);
            }
            ++work_short_0;
        }
        advance_or_action(0);
        if (frame_timer == 0 && frame_index == 5)
            work_short_0 = 1;
        return;
    }

    case 600: {
        // This 600 reverses the landing/texture call order of its peers.
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        advance_spell_frame();
        if (sequence_index != 0 || frame_timer != 0)
            return;
        if (frame_index == 4) {
            begin_spell_effect();
            emit_fighter_effect_433cc0(115, position_x,
                static_cast<float>(position_y + 155.0), facing, 1);
            finish_spell_effect(1);
        }
        if (frame_timer == 0 && frame_index == 6) {
            collision_result = 1;
            dispatch_character_wave_handle(50);
            float payload[3] = {0.0f, 25.0f, 0.0f};
            spawn_owned_object_via_manager(850, static_cast<float>(signed_facing() * 130) + position_x,
                static_cast<float>(position_y + 140.0), facing, 1, payload, 3);
        }
        return;
    }

    case 601: {
        publish_texture_state(2, 2);
        resolve_stage_surface_landing_transition();
        if (sequence_index == 0 && frame_index >= 7) {
            float adjusted = static_cast<float>(velocity_x - 0.75);
            velocity_x = adjusted;
            if (frame_index <= 11) {
                if (adjusted < 1.0f)
                    velocity_x = 1.0f;
            } else if (adjusted < 0.0f) {
                velocity_x = 0.0f;
            }
            if (collision_result) {
                ++work_short_0;
                if (static_cast<signed char>(remaining_hits) > 0 && work_short_0 >= 3) {
                    work_short_0 = 0;
                    collision_result = 0;
                }
            }
        }
        advance_spell_frame();
        if (sequence_index != 0 || frame_timer != 0)
            return;
        if (frame_index == 4) {
            begin_spell_effect();
            emit_fighter_effect_433cc0(115, position_x - static_cast<float>(signed_facing() * 40),
                static_cast<float>(position_y + 190.0), facing, 1);
            finish_spell_effect(3);
        }
        if (frame_timer == 0 && frame_index == 8)
            spawn_owned_object_via_manager(851, static_cast<float>(signed_facing() * 130) + position_x,
            static_cast<float>(position_y + 125.0), facing, 1, 0, 0);
        if (frame_timer == 0 && frame_index == 7) {
            velocity_x = 20.0f;
            dispatch_character_wave_handle(10);
            for (int angle = 0; angle < 360; angle += 45) {
                unsigned roll = random_roll(30);
                float payload[3];
                payload[0] = static_cast<float>(angle + 30.0 + static_cast<float>(roll));
                payload[1] = 20.0f;
                payload[2] = 2.0f;
                if (payload[0] >= 0.0f && payload[0] <= 180.0f)
                    spawn_owned_object_via_manager(815, static_cast<float>(signed_facing() * 55) + position_x,
                        position_y, facing, 1, payload, 3);
                else
                    spawn_owned_object_via_manager(815, static_cast<float>(signed_facing() * 55) + position_x,
                        position_y, facing, -1, payload, 3);
            }
        }
        return;
    }

    case 602: {
        publish_texture_state(2, 2);
        resolve_stage_surface_landing_transition();
        advance_spell_frame();
        if (sequence_entry(1))
            sequence_time = 0;
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 4) {
                begin_spell_effect();
                emit_fighter_effect_433cc0(115, static_cast<float>(signed_facing() * 58) + position_x,
                    static_cast<float>(position_y + 85.0), facing, 1);
                finish_spell_effect(3);
            }
            if (frame_timer == 0) {
                if (frame_index == 8) {
                    float payload[3] = {0.0f, 0.0f, 1.0f};
                    spawn_owned_object_via_manager(852, position_x,
                        static_cast<float>(position_y + 320.0 + 1000.0),
                        facing, 1, payload, 3);
                }
                if (frame_timer == 0 && frame_index == 12) {
                    collision_result = 1;
                    float payload[3] = {0.0f, 0.0f, 2.0f};
                    spawn_owned_object_via_manager(852, position_x, position_y,
                        facing, 1, payload, 3);
                    payload[2] = 3.0f;
                    spawn_owned_object_via_manager(852, position_x, position_y,
                        reverse_facing(), 1, payload, 3);
                    dispatch_character_wave_handle(12);
                    work_float_0 = static_cast<float>(random_roll(360));
                    for (int angle = 0; angle < 360; angle += 45) {
                        payload[0] = static_cast<float>(angle + 22.5 + work_float_0);
                        payload[1] = 40.0f;
                        payload[2] = 4.0f;
                        if (payload[0] >= 0.0f && payload[0] <= 180.0f)
                            spawn_owned_object_via_manager(852, position_x, position_y,
                                facing, 1, payload, 3);
                        else
                            spawn_owned_object_via_manager(852, position_x, position_y,
                                facing, -1, payload, 3);
                    }
                }
            }
        }
        if (sequence_index != 1)
            return;
        if (sequence_time % 6 == 0) {
            float payload[3] = {0.0f, 0.0f, 5.0f};
            spawn_owned_object_via_manager(852,
                static_cast<float>(static_cast<unsigned>(selector_random_roll(400)) - 200U) + position_x,
                static_cast<float>(static_cast<unsigned>(selector_random_roll(500))) + position_y,
                facing, 1, payload, 3);
        }
        if (sequence_time >= 60)
            next_sequence_block();
        return;
    }

    case 603: {
        publish_texture_state(2, 2);
        resolve_stage_surface_landing_transition();
        if (sequence_index == 1 && sequence_time >= 32) {
            next_sequence_block();
            return;
        }
        advance_spell_frame();
        if (sequence_entry(1))
            sequence_time = 0;
        if (sequence_index != 0 || frame_timer != 0)
            return;
        if (frame_index == 4) {
            begin_spell_effect();
            emit_fighter_effect_433cc0(115, static_cast<float>(signed_facing() * 60) + position_x,
                static_cast<float>(position_y + 85.0), facing, 1);
            finish_spell_effect(3);
        }
        if (frame_timer == 0 && frame_index == 12) {
            dispatch_character_wave_handle(23);
            float payload[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(853, position_x,
                static_cast<float>(position_y + 360.0), facing, 1, payload, 3);
        }
        return;
    }

    case 606: {
        publish_texture_state(2, 2);
        resolve_stage_surface_landing_transition();
        advance_spell_frame();
        if (sequence_entry(1)) {
            set_action_and_finalize(0);
            return;
        }
        if (sequence_index != 0 || frame_timer != 0)
            return;
        if (frame_index == 4) {
            begin_spell_effect();
            emit_fighter_effect_433cc0(115, position_x,
                static_cast<float>(position_y + 155.0), facing, 1);
            finish_spell_effect(2);
        }
        if (frame_timer == 0 && frame_index == 7) {
            float payload[3] = {0.0f, 20.0f, 0.0f};
            spawn_owned_object_via_manager(856, static_cast<float>(signed_facing() * 99) + position_x,
                static_cast<float>(position_y + 145.0), facing, 1, payload, 3);
            collision_result = 1;
            dispatch_character_wave_handle(13);
        }
        return;
    }

    case 607: {
        publish_texture_state(2, 2);
        resolve_stage_surface_landing_transition();
        // These entry gates precede frame advancement in the target.
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 5) {
                begin_spell_effect();
                emit_fighter_effect_433cc0(115, static_cast<float>(signed_facing() * 12) + position_x,
                    static_cast<float>(position_y + 138.0), facing, 1);
                finish_spell_effect(4);
            }
            if (frame_timer == 0 && frame_index == 11) {
                float payload[3] = {0.0f, 0.0f, 0.0f};
                spawn_owned_object_via_manager(857, position_x, position_y,
                    facing, 1, payload, 3);
                word_7b0 = 900;
                dispatch_character_wave_handle(16);
            }
        }
        advance_spell_frame();
        return;
    }

    case 609: {
        publish_texture_state(2, 2);
        resolve_stage_surface_landing_transition();
        if (sequence_index == 1 && sequence_time >= 20) {
            next_sequence_block();
            return;
        }
        advance_spell_frame();
        if (sequence_entry(1)) {
            float payload[3] = {0.0f, 0.0f, 1.0f};
            spawn_owned_object_via_manager(859, position_x,
                static_cast<float>(position_y + 100.0), facing, -1, payload, 3);
            payload[2] = 2.0f;
            spawn_owned_object_via_manager(859, position_x,
                static_cast<float>(position_y + 100.0), facing, -1, payload, 3);
            dispatch_character_wave_handle(13);
        }
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 3) {
            begin_spell_effect();
            emit_fighter_effect_433cc0(115, position_x - static_cast<float>(signed_facing() * 20),
                static_cast<float>(position_y + 180.0), facing, 1);
            finish_spell_effect(3);
        }
        return;
    }

    case 610: {
        publish_texture_state(2, 2);
        resolve_stage_surface_landing_transition();
        if (sequence_index == 1) {
            if (sequence_time % 20 == 0)
                emit_object860_triplet(false);
            if (sequence_time % 20 == 10)
                emit_object860_triplet(true);
            if (sequence_time >= 120) {
                next_sequence_block();
                return;
            }
        }
        advance_spell_frame();
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 3) {
                begin_spell_effect();
                emit_fighter_effect_433cc0(115, position_x - static_cast<float>(signed_facing() * 20),
                    static_cast<float>(position_y + 180.0), facing, 1);
                finish_spell_effect(5);
            }
            if (frame_timer == 0 && frame_index == 5) {
                float payload[3];
                payload[0] = static_cast<float>(random_roll(360));
                payload[1] = 0.0f;
                payload[2] = 4.0f;
                spawn_owned_object_via_manager(860, position_x,
                    static_cast<float>(position_y + 275.0), facing, 1, payload, 3);
            }
        }
        return;
    }

    case 650: {
        if (sequence_index == 1) {
            resolve_stage_surface_landing_transition();
        } else {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(1);
                return;
            }
        }
        publish_texture_state(2, 2);
        advance_or_action(0);
        if (sequence_entry(1)) { set_action_and_finalize(9); return; }
        if (sequence_index != 0 || frame_timer != 0) return;
        if (frame_index == 4) {
            begin_effect();
            emit_fighter_effect_433cc0(115, position_x,
                static_cast<float>(position_y + 160.0), facing, 1);
            finish_effect(1);
        }
        if (frame_timer == 0 && frame_index == 6) {
            collision_result = 1;
            dispatch_character_wave_handle(50);
            float payload[3] = {0.0f, 25.0f, 0.0f};
            spawn_owned_object_via_manager(850, static_cast<float>(signed_facing() * 130) + position_x,
                static_cast<float>(position_y + 145.0), facing, 1, payload, 3);
        }
        if (frame_timer == 0 && frame_index == 9) acceleration_y = 0.5f;
        return;
    }

    case 660: {
        publish_texture_state(2, 2);
        if (sequence_index == 1) {
            if (sequence_time % 20 == 0) emit_860_triplet(false);
            if (sequence_time % 20 == 10) emit_860_triplet(true);
            if (sequence_time >= 120) { next_sequence_block(); return; }
        }
        if (advance_frame_and_dispatch()) {
            set_action_and_finalize(9);
            acceleration_y = 0.5f;
            return;
        }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 3) {
                begin_effect();
                emit_fighter_effect_433cc0(115, position_x - static_cast<float>(signed_facing() * 20),
                    static_cast<float>(position_y + 180.0), facing, 1);
                finish_effect(5);
            }
            if (frame_timer == 0 && frame_index == 5) {
                float payload[3] = {static_cast<float>(random_roll(360)), 0.0f, 4.0f};
                spawn_owned_object_via_manager(860, position_x,
                    static_cast<float>(position_y + 275.0), facing, 1, payload, 3);
            }
        }
        return;
    }

    case 695: {
        resolve_stage_surface_landing_transition();
        advance_or_action(0);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 9) {
            dispatch_indexed_event_member(55);
            emit_fighter_effect_433cc0(140, position_x, static_cast<float>(position_y + 100.0), facing, 1);
            emit_fighter_effect_433cc0(140, position_x, static_cast<float>(position_y + 100.0), facing, 1);
            emit_fighter_effect_433cc0(140, position_x, static_cast<float>(position_y + 100.0), facing, 1);
            emit_fighter_effect_433cc0(141, position_x, static_cast<float>(position_y + 100.0), facing, -1);
            emit_fighter_effect_433cc0(142, position_x, position_y, facing, -1);
        }
        return;
    }

    case 696: {
        resolve_stage_surface_landing_transition();
        if (velocity_x > 0.0f) {
            float adjusted = static_cast<float>(velocity_x - static_cast<double>(0.85f));
            velocity_x = adjusted;
            if (adjusted < 0.0f) velocity_x = 0.0f;
        }
        advance_or_action(0);
        if (sequence_index != 0 || frame_timer != 0) return;
        if (frame_index == 3) velocity_x = 15.0f;
        if (frame_timer == 0 && frame_index == 4) dispatch_indexed_event_member(29);
        return;
    }

    case 710: {
        if (advance_frame_and_dispatch()) {
            set_action_and_finalize(700);
            face_opponent_and_flip_horizontal_velocity();
        }
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 7) {
            float payload[3] = {0.0f, 0.0f, 5.0f};
            spawn_owned_object_via_manager(900, static_cast<float>(signed_facing() * 99) + position_x,
                static_cast<float>(position_y + 145.0), facing, 1, payload, 3);
            dispatch_character_wave_handle(13);
        }
        return;
    }

    case 720: {
        if (advance_frame_and_dispatch()) {
            set_action_and_finalize(700);
            face_opponent_and_flip_horizontal_velocity();
        }
        if (sequence_index == 1 && sequence_time >= 120) { next_sequence_block(); return; }
        if (sequence_entry(1)) {
            sequence_time = 0;
            float payload[3] = {0.0f, static_cast<float>(control_step), 0.0f};
            spawn_owned_object_via_manager(910, position_x, position_y, facing, 1, payload, 3);
            emit_six_ring(25.0f, false, payload);
        }
        return;
    }

    case 730: {
        if (sequence_index == 2 || sequence_index == 3) velocity_y -= acceleration_y;
        if (sequence_index == 5 && sequence_time >= 60) { next_sequence_block(); return; }
        if (sequence_index == 7 || sequence_index == 8) steer(false);
        if (sequence_index == 9 || sequence_index == 10) {
            steer(true);
            // The raw positive test excludes unordered; an inverted <= test
            // would incorrectly select sequence7 for a NaN velocity.
            if (velocity_x > 0.0f) { select_sequence(7); return; }
        }
        if (work_short_2 >= 360 && sequence_index <= 10) {
            set_action_and_finalize(704);
            acceleration_y = 0.2f;
            return;
        }
        if (advance_frame_and_dispatch()) {
            set_action_and_finalize(700);
            face_opponent_and_flip_horizontal_velocity();
        }
        if (sequence_time != 0) return;
        if (sequence_entry(1)) {
            velocity_y = 10.0f;
            acceleration_y = 0.5f;
            velocity_x = static_cast<float>(4.0 - static_cast<float>(random_roll(8)));
        }
        if (sequence_time != 0) return;
        if (sequence_entry(4)) zero_velocity_acceleration();
        if (sequence_time != 0) return;
        if (sequence_entry(5)) {
            sequence_time = 0;
            float payload[3] = {0.0f, 0.0f, 1.0f};
            spawn_owned_object_via_manager(920, position_x, static_cast<float>(position_y + 100.0), facing, -1, payload, 3);
            payload[2] = 2.0f;
            spawn_owned_object_via_manager(920, position_x, static_cast<float>(position_y + 100.0), facing, -1, payload, 3);
            switch (g_battle_difficulty) {
            case 1:
                emit_920_ring(6.0f, 0.0, payload);
                break;
            case 2:
                emit_920_ring(6.0f, 0.0, payload);
                emit_920_ring(4.0f, 10.0, payload);
                break;
            case 3:
                emit_920_ring(6.0f, 0.0, payload);
                emit_920_ring(4.0f, 10.0, payload);
                emit_920_ring(2.0f, 20.0, payload);
                break;
            }
            dispatch_character_wave_handle(13);
        }
        if (sequence_entry(7)) face_opponent_and_flip_horizontal_velocity();
        return;
    }

    case 740: {
        switch (sequence_index) { case 1: case 2: case 3: {
            ++work_short_0;
            if (work_short_0 >= 60) {
                select_sequence(4);
                byte_655 = 1;
                finalize_sequence_entry(-1);
                publish_texture_state(2, -1);
                copy_action_word_176_to_174();
                dispatch_indexed_event_member(23);
                zero_velocity_acceleration();
                melee_invulnerable_time = 60;
                bullet_invulnerable_time = 60;
                return;
            }
            melee_invulnerable_time = 2;
            bullet_invulnerable_time = 2;
            velocity_y -= acceleration_y;
        } break; }
        advance_or_action(700);
        if (sequence_time == 0) {
            if (sequence_entry(1)) {
                if (position_x >= 640.0f) facing = -1; else facing = 1;
                float distance = static_cast<float>(640.0 - position_x);
                velocity_x = static_cast<float>(absolute_scalar_float(distance) / 60.0);
                velocity_y = 10.0f;
                acceleration_y = 0.25f;
                work_short_0 = 0;
            }
            if (sequence_entry(5)) {
                work_short_0 = 0;
                work_short_2 = 0;
                sequence_time = 0;
                break;
            }
        }
        break;
    }

    case 770: {
        advance_or_action(700);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 10) {
            byte_655 = 1;
            finalize_sequence_entry(-1);
            publish_texture_state(2, -1);
            copy_action_word_176_to_174();
            control_step = 0;
            control_phase = 1;
            control_word_1 = 0;
            control_delay = 0;
            control_word_0 = 0;
            dispatch_indexed_event_member(23);
        }
        return;
    }

    case 780: {
        if (sequence_index <= 3) {
            ++work_short_3;
            // The target multiplies by the double widening of 0.95f and
            // truncates before any float store: 20 becomes18, not19.
            work_short_4 = static_cast<short>(work_short_4 * static_cast<double>(0.95f));
            if (work_short_3 <= 180) {
                work_short_1 += 2;
                position_y = static_cast<float>(lookup_orientation_sine_quantized_abs(
                    static_cast<float>(work_short_1)) * 20.0 + static_cast<float>(work_short_4 + 100));
            } else if (work_short_0 < 3) {
                work_short_1 += 2;
                position_y = static_cast<float>(lookup_orientation_sine_quantized_abs(
                    static_cast<float>(work_short_1)) * 20.0 + 100.0);
            } else {
                work_short_1 += 2;
                float adjusted = static_cast<float>(position_y - 1.0);
                position_y = adjusted;
                if (adjusted <= stage_surface_height_at_x(this)) {
                    zero_velocity_acceleration();
                    position_y = stage_surface_height_at_x(this);
                    set_action_and_finalize(700);
                    position_x = 800.0f;
                }
            }
            work_float_0 = static_cast<float>(work_float_0 + 2.0);
            position_x = static_cast<float>(lookup_orientation_cosine_quantized_abs(work_float_0)
                * work_float_1 + 800.0);
            if (sequence_index == 1) {
                double sine = lookup_orientation_sine_quantized_abs(work_float_0);
                int direction = signed_facing();
                if (direction * sine > 0.0) { next_sequence_block(); return; }
            }
            if (sequence_index == 3) {
                double sine = lookup_orientation_sine_quantized_abs(work_float_0);
                int direction = signed_facing();
                if (direction * sine < 0.0) { select_sequence(0); return; }
            }
            if (work_short_0 > 0) {
                if (work_short_0 == 1) {
                    work_short_0 = 2;
                    float payload[3] = {0.0f, 0.0f, 0.0f};
                    spawn_owned_object_via_manager(898, 800.0f, -100.0f, facing, 1, payload, 3);
                    payload[2] = 1.0f;
                    spawn_owned_object_via_manager(898, 800.0f, -100.0f, facing, -1, payload, 3);
                    payload[2] = 2.0f;
                    spawn_owned_object_via_manager(898, 800.0f, -100.0f, facing, 1, payload, 3);
                    dispatch_character_wave_handle(23);
                }
                if (color_red < 240) {
                    color_red += 15;
                    color_green += 15;
                    color_blue += 15;
                } else {
                    color_red = 255;
                    color_green = 255;
                    color_blue = 255;
                }
                if (work_short_0 == 3) {
                    float adjusted = static_cast<float>(work_float_1 - 2.0);
                    work_float_1 = adjusted;
                    if (adjusted < 0.0f) work_float_1 = 0.0f;
                }
            }
        }
        advance_or_action(700);
        return;
    }

    case 781: {
        ++word_7b2;
        if (word_7b2 > 255) word_7b2 = 255;
        switch (sequence_index) { case 0: {
            if (sequence_time % 15 == 0) {
                float payload[3] = {0.0f, 0.0f, static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(2))) + 1.0)};
                spawn_owned_object_via_manager(995,
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(640))),
                    -200.0f,
                    static_cast<signed char>(1 - 2 * (static_cast<unsigned>(selector_random_roll(100)) < 50)),
                    1, payload, 3);
                advance_frame_and_dispatch();
                return;
            }
        } break; case 1: {
            expiry_flag = 1;
            set_shared_first_target(1, 640.0f);
            set_shared_second_target(1, 0.0f);
            set_shared_third_target(1, 1.0f);
            if (work_short_1 == 0) {
                double step_y = work_float_0; work_float_1 = static_cast<float>(step_y + work_float_1);
                work_float_0 = static_cast<float>(work_float_0 - 0.5);
                field_7b4 = work_float_1;
                if (work_float_1 <= 0.0f) {
                    work_float_1 = 0.0f;
                    work_short_1 = 1;
                    field_7b4 = 0.0f;
                }
            }
            reinterpret_cast<IkuEventPairView *>(reinterpret_cast<unsigned char *>(this) + 0x130)
            ->set_global_pair(0.0f, field_7b4);
            if (work_short_1 == 1) { set_action_and_finalize(700); return; }
        } break; }
        break;
    }

    case 795: {
        if (sequence_index == 0) {
            velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.3f));
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(1);
                { restore_surface_motion(); return; }
            }
        }
        advance_or_action(700);
        return;
    }

    case 797: {
        {
            if (sequence_index == 0 || sequence_index == 1) {
                if (velocity_y > 0.0f) {
                    select_sequence(2);
                    emit_six_ring(15.0f, true);
                    return;
                }
                velocity_y -= acceleration_y;
            }
            if (sequence_index == 2 || sequence_index == 3) {
                velocity_x = static_cast<float>(velocity_x * static_cast<double>(0.93f));
                if (velocity_x < 2.0f) {
                    ++work_short_0;
                    if (work_short_0 >= 20) { select_sequence(4); return; }
                }
                acceleration_y = static_cast<float>(acceleration_y * static_cast<double>(0.95f));
                velocity_y -= acceleration_y;
            }
            if (sequence_index == 4 || sequence_index == 5) {
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.15f));
                velocity_x = static_cast<float>(velocity_x - static_cast<double>(0.1f));
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    set_action_and_finalize(10);
                    position_x = 480.0f;
                    { restore_surface_motion(); return; }
                }
            }
            advance_frame_and_dispatch();
            return;
        }
    }

    case 798: {
        {
            if (sequence_index == 0 || sequence_index == 1) {
                if (velocity_y > 0.0f) {
                    select_sequence(2);
                    emit_six_ring(15.0f, true);
                    return;
                }
                velocity_y -= acceleration_y;
            }
            if (sequence_index == 2 || sequence_index == 3) {
                velocity_x = static_cast<float>(velocity_x * static_cast<double>(0.93f));
                if (velocity_x < 2.0f) {
                    ++work_short_0;
                    if (work_short_0 >= 20) { select_sequence(4); return; }
                }
                acceleration_y = static_cast<float>(acceleration_y * static_cast<double>(0.95f));
                velocity_y -= acceleration_y;
            }
            if (sequence_index == 4 || sequence_index == 5) {
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.15f));
                velocity_x = static_cast<float>(velocity_x - static_cast<double>(0.1f));
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    set_action_and_finalize(709);
                    position_x = 800.0f;
                    { restore_surface_motion(); return; }
                }
            }
            advance_frame_and_dispatch();
            return;
        }
    }

    default:
        update_common_action_state();
        return;
    }
    advance_frame_and_dispatch();
}

typedef char Iku_off_ec[(offsetof(IkuActionStateView, position_x) == 0xec) ? 1 : -1];
typedef char Iku_off_104[(offsetof(IkuActionStateView, facing) == 0x104) ? 1 : -1];
typedef char Iku_off_110[(offsetof(IkuActionStateView, color_blue) == 0x110) ? 1 : -1];
typedef char Iku_off_13c[(offsetof(IkuActionStateView, current_action) == 0x13c) ? 1 : -1];
typedef char Iku_off_170[(offsetof(IkuActionStateView, opponent) == 0x170) ? 1 : -1];
typedef char Iku_off_186[(offsetof(IkuActionStateView, hit_stop) == 0x186) ? 1 : -1];
typedef char Iku_off_47e[(offsetof(IkuActionStateView, landing_slide) == 0x47e) ? 1 : -1];
typedef char Iku_off_482[(offsetof(IkuActionStateView, spirit) == 0x482) ? 1 : -1];
typedef char Iku_off_48a[(offsetof(IkuActionStateView, pending_time_stop) == 0x48a) ? 1 : -1];
typedef char Iku_off_4a8[(offsetof(IkuActionStateView, melee_invulnerable_time) == 0x4a8) ? 1 : -1];
typedef char Iku_off_4b8[(offsetof(IkuActionStateView, weather) == 0x4b8) ? 1 : -1];
typedef char Iku_off_606[(offsetof(IkuActionStateView, skill_level_2) == 0x606) ? 1 : -1];
typedef char Iku_off_655[(offsetof(IkuActionStateView, byte_655) == 0x655) ? 1 : -1];
typedef char Iku_off_6b4[(offsetof(IkuActionStateView, input_horizontal) == 0x6b4) ? 1 : -1];
typedef char Iku_off_72c[(offsetof(IkuActionStateView, fighter_category) == 0x72c) ? 1 : -1];
typedef char Iku_off_730[(offsetof(IkuActionStateView, work_short_0) == 0x730) ? 1 : -1];
typedef char Iku_off_73c[(offsetof(IkuActionStateView, work_float_0) == 0x73c) ? 1 : -1];
typedef char Iku_off_750[(offsetof(IkuActionStateView, work_flag_0) == 0x750) ? 1 : -1];
typedef char Iku_off_764[(offsetof(IkuActionStateView, control_word_0) == 0x764) ? 1 : -1];
typedef char Iku_off_78c[(offsetof(IkuActionStateView, expiry_flag) == 0x78c) ? 1 : -1];
typedef char Iku_off_7a0[(offsetof(IkuActionStateView, default_center_x) == 0x7a0) ? 1 : -1];
typedef char Iku_off_7b0[(offsetof(IkuActionStateView, word_7b0) == 0x7b0) ? 1 : -1];
typedef char Iku_off_7b4[(offsetof(IkuActionStateView, field_7b4) == 0x7b4) ? 1 : -1];
typedef char IkuPeer_off[(offsetof(IkuPeerView, health) == 0x174 && offsetof(IkuPeerView, time_stop) == 0x48c) ? 1 : -1];

} // namespace th105
