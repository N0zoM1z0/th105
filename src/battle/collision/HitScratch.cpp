#include "Collision.hpp"

namespace th105 {

namespace {

struct InfoManagerCounterView;

typedef void (__thiscall *CounterStepCallback)(
    InfoManagerCounterView *manager,
    int mode,
    int player_index,
    int counter_steps);

struct InfoManagerCounterView {
    CounterStepCallback *vtable;
};

} // namespace

void CollisionContext::reset_hit_exchange_scratch(
    Character *owner,
    Character *target)
{
    target->health_bar_target = target->attack_state.health;
    target->limit = 0;
    owner->combo_hits = 0;
    owner->combo_rate = 1.0f;
    owner->combo_damage = 0;
    owner->combo_limit = 0;
    owner->combo_modifiers = 0;
    g_info_manager->indexed_entries[
        owner->player_index
    ].reset_info_manager_indexed_entry();
}

void Character::crush_spirit_orbs(char count)
{
    int requested_steps = static_cast<int>(count);
    int completed_steps = 0;

    if (requested_steps > 0) {
        do {
            if (max_spirit <= 0) {
                return;
            }

            max_spirit -= 200;
            if (max_spirit < 0) {
                max_spirit = 0;
            }

            spirit = max_spirit;
            spirit_regen_delay = 0;

            InfoManagerCounterView *manager =
                reinterpret_cast<InfoManagerCounterView *>(g_info_manager);
            manager->vtable[6](
                manager,
                1,
                player_index,
                max_spirit / 200);

            ++completed_steps;
        } while (completed_steps < requested_steps);
    }
}

} // namespace th105
