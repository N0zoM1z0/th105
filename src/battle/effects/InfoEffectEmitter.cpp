#include "battle/info/InfoManager.hpp"

namespace th105 {

InfoEffectObject *CInfoManagerBase::emit_effect(
    int effect_id, float x, float y, int facing, int flag)
{
    return hud_effects.spawn_effect(effect_id, x, y,
        static_cast<unsigned char>(facing), static_cast<unsigned char>(flag), 0);
}

} // namespace th105
