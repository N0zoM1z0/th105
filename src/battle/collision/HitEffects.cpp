#include "Collision.hpp"
#include "battle/SharedBattleRuntime.hpp"

namespace th105 {

void CBattleManagerBase::emit_effect_at_collision_center(
    short effect_code,
    unsigned char direction)
{
    CEffectManager<EffectObject> *pool = g_battle_effect_pool;
    pool->spawn_effect(
        effect_code,
        static_cast<float>(overlap_left + overlap_right) * 0.5,
        -static_cast<float>(overlap_top + overlap_bottom) * 0.5,
        direction,
        1,
        0);
}

} // namespace th105
