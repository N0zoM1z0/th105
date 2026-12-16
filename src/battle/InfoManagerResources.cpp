#include "InfoManager.hpp"

namespace th105 {

void CInfoManagerBase::load_resources()
{
    reinterpret_cast<InfoManagerResourceView *>(this)->effect_manager_04()
        .load_effect_resource_and_preallocate("data/infoEffect/effect.pat", 0);
    combo_100.load_combo_46a8c0();
}

void CInfoManagerBase::release_resources()
{
    InfoManagerResourceView *view = reinterpret_cast<InfoManagerResourceView *>(this);
    view->upper_design_98().release_design();
    view->lower_design_cc().release_design();
    combo_100.release_combo_46a610();
    view->effect_manager_04().clear_effects_and_resources();
}

} // namespace th105
