#include "InfoManager.hpp"
#include "ui/design/DesignObjects.hpp"

namespace th105 {

CInfoManagerNormal::CInfoManagerNormal()
{
    CInfoManagerNormal::load_resources();
}

CInfoManagerNormal::~CInfoManagerNormal()
{
    upper.virtual_cleanup();
    lower.virtual_cleanup();
    combo.release_combo();
    effect_004.clear_effects_and_resources();
}

void CInfoManagerNormal::load_resources()
{
    effect_004.load_effect_resource_and_preallocate("data/infoEffect/effect.pat", 0);
    combo.load_combo();
    upper.load("data/battle/battleUpper.dat");
    lower.load("data/battle/battleUnder.dat");
    records[0].initialize(0, &upper, &lower, &effect_004);
    records[1].initialize(1, &upper, &lower, &effect_004);
    for (int i = 0; i < 2; ++i) {
        upper.bind_object_alt(&numbers[i], 100 + i);
        static_cast<CDesignNumber *>(numbers[i])->number_18.bind_value(&counter_488);
    }
    slide_progress = 0;
}

} // namespace th105
