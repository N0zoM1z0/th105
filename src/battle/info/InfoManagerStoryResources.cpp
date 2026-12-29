#include "InfoManager.hpp"

namespace th105 {

void CInfoManagerStory::load_resources()
{
    CInfoManagerBase::load_resources();
    upper.load("data/battle/battleUpperStory.dat");
    lower.load("data/battle/battleUnderStory.dat");

    InfoEffectManager *effect = &hud_effects;
    player_panel.initialize(0, &upper, &lower, effect);
    opponent_panel.initialize_story(&upper, &lower, effect);
}

} // namespace th105
