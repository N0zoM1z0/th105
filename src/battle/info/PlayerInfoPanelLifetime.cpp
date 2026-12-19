#include "InfoManagerResources.hpp"
#include "battle/effects/EffectObjectHierarchy.hpp"

namespace th105 {

PlayerInfoPanel::PlayerInfoPanel()
{
    owned_effect[0] = 0;
    owned_effect[1] = 0;
    owned_effect[2] = 0;
    owned_effect[3] = 0;
    owned_effect[4] = 0;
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
    release_effect(owned_effect[0]);
    release_effect(owned_effect[1]);
    release_effect(owned_effect[2]);
    release_effect(owned_effect[3]);
    release_effect(owned_effect[4]);
}

} // namespace th105
