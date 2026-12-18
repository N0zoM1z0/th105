#include "battle/collision/Collision.hpp"

namespace th105 {

extern int g_weather;

struct FighterEmbeddedState3d0 {
    void step();
};

struct BattleSceneRendererVtable {
    void *unused_00;
    void *unused_04;
    void *unused_08;
    void *unused_0c;
    void *unused_10;
    void *unused_14;
    void (__thiscall *notify_counter_threshold)(
        void *renderer, int mode, int player_index, int counter_steps);
};

struct BattleSceneRendererView {
    BattleSceneRendererVtable *vtable;
};

struct FighterIndexedEventDispatchView {
    void dispatch_action_indexed_event(unsigned event_index);
};

namespace {

short &fighter_short(Character *fighter, unsigned offset)
{
    return *reinterpret_cast<short *>(
        reinterpret_cast<unsigned char *>(fighter) + offset);
}

} // namespace

void __fastcall process_fighter_transient_status(Character *fighter)
{
    unsigned char *raw = reinterpret_cast<unsigned char *>(fighter);
    if (fighter->time_stop != 0) {
        --fighter->time_stop;
    }
    if (fighter->pending_time_stop != 0) {
        fighter->time_stop = fighter->pending_time_stop;
        fighter->pending_time_stop = 0;
    }

    fighter->corner_pushback = 0.0f;
    fighter->x_scale_4dc = 1.0f;
    fighter->y_scale_4e0 = 1.0f;

    if (fighter->attack_state.health < 0) {
        fighter->attack_state.health = 0;
    }
    if (fighter->health_bar_target < 0) {
        fighter->health_bar_target = 0;
    }
    if (fighter->attack_state.health > fighter->attack_state.max_health) {
        fighter->attack_state.health = fighter->attack_state.max_health;
    }
    if (!is_state_13c_in_32_95(fighter)) {
        fighter->health_bar_target = fighter->attack_state.health;
    }

    reinterpret_cast<FighterEmbeddedState3d0 *>(raw + 0x3d0)->step();

    int &countdown_670 = *reinterpret_cast<int *>(raw + 0x670);
    if (countdown_670 > 0) {
        --countdown_670;
    }

    unsigned short const weather_seal_time =
        *reinterpret_cast<unsigned short *>(raw + 0x4b2);
    if (weather_seal_time != 0) {
        fighter->weather = 16;
    } else {
        fighter->weather = g_weather;
    }

    signed char *entry = fighter->skill_levels;
    if (fighter->unknown_4e5 != 0) {
        int remaining = 32;
        do {
            *entry = entry[32] < 0 ? 0 : 4;
            ++entry;
        } while (--remaining != 0);
    } else {
        int remaining = 32;
        do {
            unsigned int const value =
                static_cast<unsigned char>(entry[32]);
            *entry++ = static_cast<signed char>(
                static_cast<signed char>(value) < 0 ? 0 : value);
        } while (--remaining != 0);
    }
}

void __fastcall update_fighter_counter_thresholds(Character *fighter)
{
    short const counter = fighter->max_spirit;
    if (counter < 1000) {
        short const accumulated = fighter->accumulated_counter_488;
        if (accumulated < 4800) {
            if (fighter->weather == 8) {
                fighter->accumulated_counter_488 = accumulated + 50;
            } else {
                if (counter <= 800) {
                    fighter->accumulated_counter_488 = accumulated + 5;
                }
                if (counter <= 600) {
                    fighter->accumulated_counter_488 += 2;
                }
                if (counter <= 400) {
                    fighter->accumulated_counter_488 += 3;
                }
                if (counter <= 200) {
                    fighter->accumulated_counter_488 += 8;
                }
                if (counter <= 0) {
                    fighter->accumulated_counter_488 += 10;
                }
            }

            if (fighter->accumulated_counter_488 >= 4800) {
                BattleSceneRendererView *renderer =
                    reinterpret_cast<BattleSceneRendererView *>(g_info_manager);
                renderer->vtable->notify_counter_threshold(
                    renderer,
                    2,
                    fighter->player_index,
                    counter / 200);
                fighter->max_spirit += 200;
                fighter->accumulated_counter_488 = 0;
            }
        }
    }

    if (fighter->spirit_regen_delay != 0) {
        --fighter->spirit_regen_delay;
        return;
    }

    if (fighter->weather == 4) {
        fighter->spirit += 12;
    } else {
        fighter->spirit += 6;
    }
    if (fighter->max_spirit < fighter->spirit) {
        fighter->spirit = fighter->max_spirit;
    }
}

void __fastcall decrement_fighter_timers_and_cleanup(void *raw_fighter)
{
    Character *fighter = static_cast<Character *>(raw_fighter);
    if (fighter->attack_state.opponent->time_stop != 0) {
        return;
    }
    if (fighter->attack_state.hit_stop != 0) {
        --fighter->attack_state.hit_stop;
        return;
    }

    short const countdown_6a0 = fighter_short(fighter, 0x6a0);
    if (countdown_6a0 > 0) {
        fighter_short(fighter, 0x6a0) = countdown_6a0 - 1;
    }
    if (fighter->value_4a0 != 0) {
        --fighter->value_4a0;
    }

    if (fighter->limit != 0) {
        if (fighter->current_action >= 197 && fighter->current_action <= 199) {
            short *raw = reinterpret_cast<short *>(fighter);
            raw[594] = 0;
            raw[593] = 0;
        } else if (fighter->field_4a4 == 0 &&
                   !is_state_13c_in_32_95(fighter)) {
            short *raw = reinterpret_cast<short *>(fighter);
            raw[594] = 0;
            raw[593] = 0;
        }
    }
    if (fighter->field_4a4 != 0) {
        if (is_state_13c_in_32_95(fighter)) {
            fighter->field_4a4 = 0;
        } else {
            --fighter->field_4a4;
        }
    }

    if (fighter->melee_invulnerable_time != 0) {
        --fighter->melee_invulnerable_time;
    }
    if (fighter->grab_invulnerable_time != 0) {
        --fighter->grab_invulnerable_time;
    }
    if ((fighter->attack_state.collision_frame->flags_4c & 0x1000) != 0) {
        fighter->grab_invulnerable_time = 10;
    }
    if (fighter->bullet_invulnerable_time != 0) {
        --fighter->bullet_invulnerable_time;
    }
    if (fighter->guard_disabled_time != 0) {
        --fighter->guard_disabled_time;
    }
    if (fighter->graze_time != 0) {
        --fighter->graze_time;
    }
    if (fighter->statistic_candidate > 0) {
        --fighter->statistic_candidate;
    }

    short &gate_4b0 = fighter_short(fighter, 0x4b0);
    short &weather_seal_time = fighter_short(fighter, 0x4b2);
    if (gate_4b0 > 0) {
        --gate_4b0;
    }
    if (weather_seal_time > 0) {
        --weather_seal_time;
    }

    signed char threshold_state = 5;
    if (fighter->card_gauge >= 500 &&
        fighter->hand_count < threshold_state &&
        fighter->fighter_category != 2) {
        fighter->prepare_next_spell_sequence_entry();
        reinterpret_cast<FighterIndexedEventDispatchView *>(fighter)
            ->dispatch_action_indexed_event(0x24);
        fighter->card_gauge = 0;
        update_fighter_counter_thresholds(fighter);
        return;
    }
    if (fighter->hand_count >= threshold_state) {
        fighter->card_gauge = 0;
    }

    update_fighter_counter_thresholds(fighter);
}

} // namespace th105
