#include "DesignBaseLifetime.hpp"

void CDesignBase::find_object(th105::UiDesignObject **object, int object_id)
{
    std::map<unsigned int, ::CDesignObjectBase *>::iterator it = object_tree_20.find(object_id);
    if (it == object_tree_20.end())
        *object = 0;
    else
        *object = reinterpret_cast<th105::UiDesignObject *>(it->second);
}
