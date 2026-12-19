#include "InfoManager.hpp"

namespace th105 {

void CInfoManagerStory::load_resources()
{
    CInfoManagerBase::load_resources();
    upper.load("data/battle/battleUpperStory.dat");
    lower.load("data/battle/battleUnderStory.dat");

    InfoEffectManager *effect = &effect_004;
    record_498.initialize(0, &upper, &lower, effect);
    record_590.initialize_story(&upper, &lower, effect);
}

} // namespace th105
