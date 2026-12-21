#include "Collision.hpp"
#include "battle/effects/EffectObjectHierarchy.hpp"
#include "battle/info/InfoManager.hpp"

namespace th105 {


void CBattleManagerBase::reset_hit_exchange_scratch(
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
    g_info_manager->combo_counters[
        owner->player_index
    ].reset_combo();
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

            max_spirit -= SpiritPerOrb;
            if (max_spirit < 0) {
                max_spirit = 0;
            }

            spirit = max_spirit;
            spirit_regen_delay = 0;

            g_info_manager->emit_record_effect(InfoEffectObject::SpiritOrbCrushed,
                player_index,
                max_spirit / SpiritPerOrb);

            ++completed_steps;
        } while (completed_steps < requested_steps);
    }
}

} // namespace th105
