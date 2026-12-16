#include "InfoManager.hpp"
#include "ui/CNumberRuntime.hpp"

namespace th105 {

CInfoManagerNormal::CInfoManagerNormal()
{
    CInfoManagerNormal::load_resources();
}

CInfoManagerNormal::~CInfoManagerNormal()
{
    InfoManagerResourceView *view = reinterpret_cast<InfoManagerResourceView *>(this);
    view->upper_design_98().release_design();
    view->lower_design_cc().release_design();
    combo_100.release_combo_46a610();
    view->effect_manager_04().clear_effects_and_resources();
}

void CInfoManagerNormal::load_resources()
{
    InfoManagerResourceView *view = reinterpret_cast<InfoManagerResourceView *>(this);
    view->effect_manager_04().load_effect_resource_and_preallocate("data/infoEffect/effect.pat", 0);
    combo_100.load_combo_46a8c0();
    view->upper_design_98().load_design("data/battle/battleUpper.dat");
    view->lower_design_cc().load_design("data/battle/battleUnder.dat");
    records_498[0].initialize_46fd20(0, &view->upper_design_98(), &view->lower_design_cc(), &effect_004);
    records_498[1].initialize_46fd20(1, &view->upper_design_98(), &view->lower_design_cc(), &effect_004);
    for (int i = 0; i < 2; ++i) {
        upper_098.bind_object_alt(&numbers_48c[i], 100 + i);
        reinterpret_cast<CNumber *>(reinterpret_cast<unsigned char *>(numbers_48c[i]) + 0x18)
            ->bind_value(&counter_488);
    }
    state_494 = 0;
}

} // namespace th105
