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
    int quantity,
    int scalar_per_thousand,
    short forwarded_counter_delta,
    signed char use_dynamic_scalar)
{
    th105::g_scene_renderer->
        apply_forwarded_quantity_to_pair(
            reinterpret_cast<th105::AttackCandidate *>(this),
            attack_state.opponent,
            quantity,
            scalar_per_thousand,
            forwarded_counter_delta,
            use_dynamic_scalar);
}
