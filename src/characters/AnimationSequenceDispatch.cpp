#include "AnimationSequenceVirtuals.hpp"
#include "audio/WaveService.hpp"
#include "battle/BattleManagerBase.hpp"

#include "battle/collision/Collision.hpp"

namespace th105 {




} // namespace th105

void AttackObject::dispatch_character_wave_handle(unsigned index)
{
    if (index <= 0x3f)
        th105::g_wave_service_lifetime.dispatch_wave_handle(attack_state.wave_handles[index].value);
}

void AttackObject::forward_hit_quantity(
    int base_damage,
    int combo_rate_per_thousand,
    short combo_hit_delta,
    signed char use_live_damage_scale)
{
    th105::g_scene_renderer->
        apply_forwarded_damage(
            reinterpret_cast<::AttackObject *>(this),
            attack_state.opponent,
            base_damage,
            combo_rate_per_thousand,
            combo_hit_delta,
            use_live_damage_scale);
}
