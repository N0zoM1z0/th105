#include "DesignBaseLifetime.hpp"

// The distinct 420B90 body uses the same native map and checked iterator ABI.
// Original method spelling and source partition remain unknown.
void CDesignBase::bind_object_alt(th105::UiDesignObject **object, int object_id)
{
    std::map<unsigned int, ::CDesignObjectBase *>::iterator it =
        object_tree.find(object_id);
    if (it == object_tree.end())
        *object = 0;
    else
        *object = reinterpret_cast<th105::UiDesignObject *>(it->second);
}
