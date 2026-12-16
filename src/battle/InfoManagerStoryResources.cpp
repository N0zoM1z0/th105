#include "InfoManager.hpp"

namespace th105 {

void CInfoManagerStory::load_resources()
{
    CInfoManagerBase::load_resources();
    InfoManagerResourceView *view = reinterpret_cast<InfoManagerResourceView *>(this);

    InfoDesignResourceSubobject *upper = &view->upper_design_98();
    upper->load_design("data/battle/battleUpperStory.dat");

    InfoDesignResourceSubobject *lower = &view->lower_design_cc();
    lower->load_design("data/battle/battleUnderStory.dat");

    InfoEffectManager *effect = &effect_004;
    record_498.initialize_46fd20(0, upper, lower, effect);
    record_590.initialize_story_471c10(upper, lower, effect);
}

} // namespace th105
