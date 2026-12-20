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
    combo_display.release_combo();
    hud_effects.clear_effects_and_resources();
}

void CInfoManagerNormal::load_resources()
{
    hud_effects.load_effect_resource_and_preallocate("data/infoEffect/effect.pat", 0);
    combo_display.load_combo();
    upper.load("data/battle/battleUpper.dat");
    lower.load("data/battle/battleUnder.dat");
    records[0].initialize(0, &upper, &lower, &hud_effects);
    records[1].initialize(1, &upper, &lower, &hud_effects);
    for (int i = 0; i < 2; ++i) {
        upper.bind_object_alt(&weather_numbers[i], 100 + i);
        static_cast<CDesignNumber *>(weather_numbers[i])->number_18.bind_value(&weather_seconds);
    }
    slide_progress = 0;
}

} // namespace th105
