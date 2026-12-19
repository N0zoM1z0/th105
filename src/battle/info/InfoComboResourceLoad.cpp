#include "InfoComboRuntime.hpp"

namespace th105 {
void ComboDisplay::load_combo()
{
    design.load("data/battle/combo.dat");
    ::CDesignObjectBase *found;
    design.bind_object_alt(&found,1000);
    {
        CDesignNumber *object=static_cast<CDesignNumber *>(found);
        object->number_18.bind_value(&hits);
        object->enabled=true;
    }
    design.bind_object_alt(&found,1001);
    {
        CDesignNumber *object=static_cast<CDesignNumber *>(found);
        object->number_18.bind_value(&rate_percent);
        object->enabled=true;
    }
    design.bind_object_alt(&found,1002);
    {
        CDesignNumber *object=static_cast<CDesignNumber *>(found);
        object->number_18.bind_value(&limit);
        object->enabled=true;
    }
    design.bind_object_alt(&found,1003);
    {
        CDesignNumber *object=static_cast<CDesignNumber *>(found);
        object->number_18.bind_value(&damage);
        object->enabled=true;
    }
    design.bind_object_alt(&labels[0],2103);
    design.bind_object_alt(&labels[1],2104);
    design.bind_object_alt(&labels[2],2105);
    design.bind_object_alt(&labels[3],2100);
    design.bind_object_alt(&labels[4],2101);
    design.bind_object_alt(&labels[5],2102);
}
}
