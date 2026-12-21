#include "DesignBaseLifetime.hpp"

// The distinct 420B90 body uses the same native map and checked iterator ABI.
// Original method spelling and source partition remain unknown.
void CDesignBase::bind_object_alt(::CDesignObjectBase **object, int object_id)
{
    std::map<unsigned int, ::CDesignObjectBase *>::iterator it =
        objects_by_id.find(object_id);
    if (it == objects_by_id.end())
        *object = 0;
    else
        *object = it->second;
}
