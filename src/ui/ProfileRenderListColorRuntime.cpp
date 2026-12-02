#include "DesignBaseLifetime.hpp"
#include "DesignObjects.hpp"

namespace th105 {

void CDesignBase::set_color(unsigned int color)
{
    for (std::list<CDesignObjectBase *>::iterator it = objects_14.begin();
         it != objects_14.end(); ++it) {
        (*it)->set_color(color);
    }
}

} // namespace th105
