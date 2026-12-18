#include "ui/design/DesignBaseLifetime.hpp"
#include "ui/design/DesignObjects.hpp"

void CDesignBase::set_color(unsigned int color)
{
    for (std::list<CDesignObjectBase *>::iterator it = objects.begin();
         it != objects.end(); ++it) {
        (*it)->set_color(color);
    }
}
