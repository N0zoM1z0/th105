#include "DesignBaseLifetime.hpp"

// 0x00420B90: the same map and checked iterator.
void CDesignBase::bind_object_alt(::CDesignObjectBase **object, int object_id)
{
    std::map<unsigned int, ::CDesignObjectBase *>::iterator it =
        objects_by_id.find(object_id);
    if (it == objects_by_id.end())
        *object = 0;
    else
        *object = it->second;
}
