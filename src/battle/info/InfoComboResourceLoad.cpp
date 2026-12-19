#include "InfoComboRuntime.hpp"

namespace th105 {
void InfoComboResourceRuntimeView::load_combo()
{
    design.load("data/battle/combo.dat");
    ::CDesignObjectBase *found;
    design.bind_object_alt(&found,1000);
    {
        CDesignNumber *object=reinterpret_cast<CDesignNumber *>(found);
        object->number_18.bind_value(&value_5c);
        object->enabled=true;
    }
    design.bind_object_alt(&found,1001);
    {
        CDesignNumber *object=reinterpret_cast<CDesignNumber *>(found);
        object->number_18.bind_value(&value_64);
        object->enabled=true;
    }
    design.bind_object_alt(&found,1002);
    {
        CDesignNumber *object=reinterpret_cast<CDesignNumber *>(found);
        object->number_18.bind_value(&value_68);
        object->enabled=true;
    }
    design.bind_object_alt(&found,1003);
    {
        CDesignNumber *object=reinterpret_cast<CDesignNumber *>(found);
        object->number_18.bind_value(&value_60);
        object->enabled=true;
    }
    design.bind_object_alt(reinterpret_cast<::CDesignObjectBase **>(&items[0]),2103);
    design.bind_object_alt(reinterpret_cast<::CDesignObjectBase **>(&items[1]),2104);
    design.bind_object_alt(reinterpret_cast<::CDesignObjectBase **>(&items[2]),2105);
    design.bind_object_alt(reinterpret_cast<::CDesignObjectBase **>(&items[3]),2100);
    design.bind_object_alt(reinterpret_cast<::CDesignObjectBase **>(&items[4]),2101);
    design.bind_object_alt(reinterpret_cast<::CDesignObjectBase **>(&items[5]),2102);
}
}
