#include "AnimationSequenceVirtuals.hpp"
#include "audio/WaveService.hpp"
#include "battle/BattleManagerBase.hpp"

#include "battle/collision/Collision.hpp"

void AttackObject::play_character_sound(unsigned index)
{
    if (index <= 63)
        th105::g_wave_service_lifetime.play_sound(attack_state.wave_handles[index].value);
}

void AttackObject::deal_direct_damage(int base_damage, int combo_rate_per_thousand,
                                      short combo_hit_delta, signed char use_live_damage_scale)
{
    th105::g_scene_renderer->apply_direct_damage(
        static_cast< ::AttackObject *>(this), attack_state.opponent, base_damage,
        combo_rate_per_thousand, combo_hit_delta, use_live_damage_scale);
}
