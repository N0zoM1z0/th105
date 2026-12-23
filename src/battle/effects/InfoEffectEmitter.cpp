#include "battle/info/InfoManager.hpp"

namespace th105 {

InfoEffectObject *CInfoManagerBase::emit_effect(int effect_id, float x, float y, int facing,
                                                int layer)
{
    return hud_effects.spawn_effect(effect_id, x, y, facing, layer, 0);
}

} // namespace th105
