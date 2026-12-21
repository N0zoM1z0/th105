#include "DesignBaseLifetime.hpp"
#include "DesignObjects.hpp"
#include "ui/scene/Title.hpp"

void CDesignBase::virtual_cleanup()
{
    using namespace th105;
    while (!draw_order.empty()) {
        delete draw_order.back();
        draw_order.pop_back();
    }
    for (unsigned int index = 0; index < texture_handles.size(); ++index)
        g_title_resource_manager.release_title_resource_handle(
            texture_handles.at(index));
    texture_handles.clear();
}
