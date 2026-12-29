#include "InfoManagerResources.hpp"
#include "battle/effects/EffectObjectHierarchy.hpp"

namespace th105 {

PlayerInfoPanel::PlayerInfoPanel()
{
    card_ready_glows[0] = 0;
    card_ready_glows[1] = 0;
    card_ready_glows[2] = 0;
    card_ready_glows[3] = 0;
    card_ready_glows[4] = 0;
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
    release_effect(card_ready_glows[0]);
    release_effect(card_ready_glows[1]);
    release_effect(card_ready_glows[2]);
    release_effect(card_ready_glows[3]);
    release_effect(card_ready_glows[4]);
}

} // namespace th105
