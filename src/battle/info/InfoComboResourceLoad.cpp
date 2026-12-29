#include "InfoCombo.hpp"

namespace th105 {
void ComboDisplay::load_combo()
{
    design.load("data/battle/combo.dat");
    ::CDesignObjectBase *found;
    design.bind_object_alt(&found, 1000);
    {
        CDesignNumber *object = static_cast<CDesignNumber *>(found);
        object->number.bind_value(&hits);
        object->enabled = true;
    }
    design.bind_object_alt(&found, 1001);
    {
        CDesignNumber *object = static_cast<CDesignNumber *>(found);
        object->number.bind_value(&rate_percent);
        object->enabled = true;
    }
    design.bind_object_alt(&found, 1002);
    {
        CDesignNumber *object = static_cast<CDesignNumber *>(found);
        object->number.bind_value(&limit);
        object->enabled = true;
    }
    design.bind_object_alt(&found, 1003);
    {
        CDesignNumber *object = static_cast<CDesignNumber *>(found);
        object->number.bind_value(&damage);
        object->enabled = true;
    }
    design.bind_object_alt(&labels[0], 2103);
    design.bind_object_alt(&labels[1], 2104);
    design.bind_object_alt(&labels[ComboGuardCrushSlot], 2105);
    design.bind_object_alt(&labels[ComboSkillCancelSlot], 2100);
    design.bind_object_alt(&labels[ComboSpellCardCancelSlot], 2101);
    design.bind_object_alt(&labels[ComboCounterHitSlot], 2102);
}
}
