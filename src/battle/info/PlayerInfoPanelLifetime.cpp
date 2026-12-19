#include "InfoManagerResources.hpp"
#include "battle/effects/EffectObjectHierarchy.hpp"

namespace th105 {

PlayerInfoPanel::PlayerInfoPanel()
{
    ready_glow[0] = 0;
    ready_glow[1] = 0;
    ready_glow[2] = 0;
    ready_glow[3] = 0;
    ready_glow[4] = 0;
}

static __forceinline void release_effect(InfoEffectObject *&effect)
{
    if (effect != 0) {
        effect->retire();
        effect = 0;
    }
}

PlayerInfoPanel::~PlayerInfoPanel()
{
    release_effect(ready_glow[0]);
    release_effect(ready_glow[1]);
    release_effect(ready_glow[2]);
    release_effect(ready_glow[3]);
    release_effect(ready_glow[4]);
}

} // namespace th105
