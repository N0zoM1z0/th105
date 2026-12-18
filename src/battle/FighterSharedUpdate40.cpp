#include <math.h>
#include <stddef.h>

namespace th105 {

int __cdecl selector_random_roll(int limit);
extern int g_weather;
extern short g_weather_timer;

struct FighterSharedUpdate40View;
bool __fastcall is_state_13c_in_32_95(FighterSharedUpdate40View *fighter);
float __fastcall stage_surface_height_at_x(FighterSharedUpdate40View *fighter);

struct FighterSharedUpdate40View {
    void finalize_sequence_entry_45bb10(int sequence);
    void publish_texture_state(signed char texture_index, short duration);
    void emit_fighter_effect_433cc0(
        int effect_id, float x, float y, int direction, int arg5);
    int spawn_owned_object_via_manager(
        int object_id, float x, float y, int direction,
        unsigned char arg5, int arg6, int arg7);
    void update_shared_state_40();

    unsigned char unknown_000[0xec];
    float position_x;
    float position_y;
    unsigned char unknown_0f4[0x10];
    unsigned char facing;
    unsigned char unknown_105[0x37];
    short current_action;
    unsigned char unknown_13e[0x32];
    FighterSharedUpdate40View *opponent;
    short health;
    short max_health;
    unsigned char unknown_178[4];
    signed char state_17c;
    unsigned char unknown_17d[0x1b7];
    signed char player_index;
    unsigned char unknown_335[0x157];
    short time_stop;
    short guard_disabled_time;
    unsigned char unknown_490[0x12];
    short limit;
    short field_4a4;
    unsigned char unknown_4a6[0x0a];
    short gate_4b0;
    short weather_seal_time;
    short gate_4b4;
    signed char trigger_4b6;
    unsigned char unknown_4b7;
    int weather;
    float attack_multiplier;
    float damage_taken_multiplier;
    float threshold_scale_4c4;
    float source_modifier_4c8;
    float source_modifier_4cc;
    float card_gain_multiplier;
    float factor_4d4;
    float scale_4d8;
    unsigned char unknown_4dc[8];
    signed char gate_4e4;
    signed char unknown_4e5;
    signed char gate_4e6;
    signed char unknown_4e7;
    unsigned char unknown_4e8[0x1c4];
    float peer_component_6ac;
    unsigned char unknown_6b0[0x7c];
    signed char fighter_category;
    unsigned char unknown_72d[0x26];
    signed char limit_effect_shown;
    signed char skill_cancel_0;
    signed char skill_cancel_1;
    signed char skill_cancel_2;
    signed char skill_cancel_3;
    signed char skill_cancel_4;
    signed char seal_aura_active;
    signed char opponent_in_spell;
    unsigned char unknown_75b;
    int seal_aura_period;
    int seal_aura_duration;
};

#define OFFCHECK(name, off) typedef char offcheck_##name[offsetof(FighterSharedUpdate40View, name)==off?1:-1]
OFFCHECK(position_x,0xec); OFFCHECK(position_y,0xf0); OFFCHECK(facing,0x104);
OFFCHECK(current_action,0x13c); OFFCHECK(opponent,0x170);
OFFCHECK(health,0x174); OFFCHECK(state_17c,0x17c); OFFCHECK(player_index,0x334);
OFFCHECK(time_stop,0x48c); OFFCHECK(limit,0x4a2); OFFCHECK(field_4a4,0x4a4);
OFFCHECK(gate_4b0,0x4b0); OFFCHECK(weather_seal_time,0x4b2); OFFCHECK(gate_4b4,0x4b4);
OFFCHECK(trigger_4b6,0x4b6); OFFCHECK(weather,0x4b8); OFFCHECK(attack_multiplier,0x4bc);
OFFCHECK(peer_component_6ac,0x6ac); OFFCHECK(fighter_category,0x72c);
OFFCHECK(limit_effect_shown,0x753); OFFCHECK(seal_aura_active,0x759); OFFCHECK(seal_aura_period,0x75c);
OFFCHECK(seal_aura_duration,0x760);
#undef OFFCHECK

void FighterSharedUpdate40View::update_shared_state_40()
{
    if (weather_seal_time > 0 && time_stop == 0) {
        seal_aura_active = 1;
    } else if (seal_aura_duration <= 0) {
        seal_aura_active = 0;
    }

    FighterSharedUpdate40View *const peer = opponent;
    if (peer->current_action >= 600 && peer->current_action <= 689)
        opponent_in_spell = 1;
    else
        opponent_in_spell = 0;

    const short current_health = health;
    if (current_health <= 0) {
        gate_4b0 = 0;
        weather_seal_time = 0;
        gate_4b4 = 0;
    }
    if (peer->health <= 0) {
        gate_4b0 = 0;
        weather_seal_time = 0;
    }

    if (current_health <= 0 && fighter_category == 2 &&
        current_action >= 50 && current_action <= 149) {
        finalize_sequence_entry_45bb10(0);
        publish_texture_state(0, 0);
    }

    if (gate_4b4 > 0) {
        if (is_state_13c_in_32_95(this))
            gate_4b4 = 0;

        health += 4;
        if (health >= max_health)
            health = max_health;

        if (gate_4b4 % 15 == 0) {
            emit_fighter_effect_433cc0(
                151, position_x, position_y, facing, 1);
        }
        if (gate_4b4 % 10 == 0) {
            const double y = position_y;
            if (stage_surface_height_at_x(this) >= y) {
                emit_fighter_effect_433cc0(
                    150, position_x, position_y, facing, -1);
            }
        }
        --gate_4b4;
    }

    if (trigger_4b6 == 1) {
        if (g_weather != 16) {
            if (g_weather_timer >= 3) {
                g_weather_timer -= 3;
            } else {
                g_weather_timer = 0;
                trigger_4b6 = 0;
            }
        } else {
            trigger_4b6 = 0;
        }
    }

    if (limit >= 100 && limit_effect_shown == 0) {
        const float effect_y_112 = static_cast<float>(position_y + 100.0);
        emit_fighter_effect_433cc0(
            112, position_x, effect_y_112, facing, -1);
        const float effect_y_137 = static_cast<float>(position_y + 100.0);
        emit_fighter_effect_433cc0(
            137, position_x, effect_y_137, facing, -1);
        limit_effect_shown = 1;
    }

    if ((current_action < 50 || current_action > 149) && field_4a4 <= 0)
        limit_effect_shown = 0;

    float zero = 0.0f;
    if (seal_aura_active) {
        if (seal_aura_duration > 0)
            --seal_aura_duration;
        else
            seal_aura_active = 0;

        if (seal_aura_period <= 0) {
            seal_aura_period = selector_random_roll(60) + 60;

            float parameters[3];
            parameters[0] = static_cast<float>(
                static_cast<unsigned int>(selector_random_roll(360)));
            parameters[1] = static_cast<float>(
                static_cast<double>(static_cast<float>(
                    static_cast<unsigned int>(selector_random_roll(60)))) +
                90.0);
            parameters[2] = 0.0f;

            const float vertical_offset = static_cast<float>(
                25.0 - static_cast<double>(static_cast<float>(
                    static_cast<unsigned int>(selector_random_roll(50)))));
            spawn_owned_object_via_manager(
                980,
                static_cast<float>(
                    static_cast<double>(static_cast<float>(
                        static_cast<unsigned int>(selector_random_roll(100))) + position_x) -
                    50.0),
                vertical_offset + position_y,
                static_cast<unsigned char>(facing),
                static_cast<unsigned char>(
                    1 - 2 * (vertical_offset >= 0.0f)),
                reinterpret_cast<int>(parameters),
                3);
            zero = 0.0f;
                } else {
            --seal_aura_period;
                }
    }

    const int mode = weather;
    state_17c = -1;

    if (mode != 3 || weather_seal_time > 0) {
        skill_cancel_0 = 1;
        skill_cancel_1 = 1;
        skill_cancel_2 = 1;
        skill_cancel_3 = 1;
        skill_cancel_4 = 1;
    }

    card_gain_multiplier = 1.0f;
    gate_4e4 = 0;
    attack_multiplier = 1.0f;
    unknown_4e5 = 0;
    damage_taken_multiplier = 1.0f;
    gate_4e6 = 0;
    source_modifier_4cc = 1.0f;
    unknown_4e7 = 0;
    source_modifier_4c8 = 1.0f;
    guard_disabled_time = 0;
    threshold_scale_4c4 = 1.0f;
    factor_4d4 = zero;
    scale_4d8 = zero;

    if (weather_seal_time != 0)
        return;

    switch (mode) {
    case 1:
        source_modifier_4c8 = 1.25f;
        return;

    case 2:
        card_gain_multiplier = 2.0f;
        return;

    case 3:
        if (current_action <= 499 || current_action >= 600) {
            skill_cancel_0 = 0;
            skill_cancel_1 = 0;
            skill_cancel_2 = 0;
            skill_cancel_3 = 0;
            skill_cancel_4 = 0;
        }
        return;

    case 4:
        source_modifier_4cc = 1.25f;
        return;

    case 6:
        factor_4d4 = 0.5f;
        return;

    case 7:
        scale_4d8 = 0.5f;
        return;

    case 8:
        gate_4e4 = 1;
        return;

    case 9:
        unknown_4e5 = 1;
        return;

    case 17:
        gate_4e6 = 1;
        return;

    case 11:
        unknown_4e7 = 1;
        return;

    case 12:
        if (current_action <= 599 &&
            (current_action <= 99 || current_action >= 112)) {
            FighterSharedUpdate40View *const peer = opponent;
            const float delta_x = peer->position_x - position_x;
            const float absolute_delta_x = static_cast<float>(fabs(delta_x));
            float adjustment = static_cast<float>(
                (absolute_delta_x - 480.0) * 0.009999999776482582);
            if (adjustment > 3.0f)
                adjustment = 3.0f;
            else if (adjustment < -3.0f)
                adjustment = -3.0f;

            peer->peer_component_6ac =
                ((peer->position_x < position_x && facing == 1) ||
                 (peer->position_x > position_x && facing == 0xff))
                    ? peer->peer_component_6ac - adjustment
                    : adjustment;
        }
        return;

    case 13:
        threshold_scale_4c4 = zero;
        guard_disabled_time = 1;
        return;

    default:
        return;
    }
}

} // namespace th105
