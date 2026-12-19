#include "InfoManager.hpp"
#include "ui/design/CNumberRuntime.hpp"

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
    combo.release_combo();
    view->effect_manager_04().clear_effects_and_resources();
}

void CInfoManagerNormal::load_resources()
{
    InfoManagerResourceView *view = reinterpret_cast<InfoManagerResourceView *>(this);
    view->effect_manager_04().load_effect_resource_and_preallocate("data/infoEffect/effect.pat", 0);
    combo.load_combo();
    view->upper_design_98().load_design("data/battle/battleUpper.dat");
    view->lower_design_cc().load_design("data/battle/battleUnder.dat");
    records[0].initialize_46fd20(0, &view->upper_design_98(), &view->lower_design_cc(), &effect_004);
    records[1].initialize_46fd20(1, &view->upper_design_98(), &view->lower_design_cc(), &effect_004);
    for (int i = 0; i < 2; ++i) {
        upper.bind_object_alt(&numbers[i], 100 + i);
        reinterpret_cast<CNumber *>(reinterpret_cast<unsigned char *>(numbers[i]) + 0x18)
            ->bind_value(&counter_488);
    }
    slide_progress = 0;
}

} // namespace th105
