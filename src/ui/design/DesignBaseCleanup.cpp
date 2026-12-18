#include "DesignBaseLifetime.hpp"
#include "DesignObjects.hpp"
#include "ui/scene/Title.hpp"

void CDesignBase::virtual_cleanup()
{
    using namespace th105;
    while (!objects.empty()) {
        delete objects.back();
        objects.pop_back();
    }
    for (unsigned int index = 0; index < texture_handles.size(); ++index)
        g_title_resource_manager.release_title_resource_handle(
            texture_handles.at(index));
    texture_handles.clear();
}
