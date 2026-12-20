#include "InfoManager.hpp"

namespace th105 {

void CInfoManagerBase::load_resources()
{
    hud_effects.load_effect_resource_and_preallocate("data/infoEffect/effect.pat", 0);
    combo_display.load_combo();
}

void CInfoManagerBase::release_resources()
{
    upper.virtual_cleanup();
    lower.virtual_cleanup();
    combo_display.release_combo();
    hud_effects.clear_effects_and_resources();
}

} // namespace th105
