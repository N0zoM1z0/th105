#include "DesignBaseLifetime.hpp"
#include "DesignObjects.hpp"
#include "Title.hpp"

namespace th105 {

void CDesignBase::virtual_cleanup()
{
    while (!objects_14.empty()) {
        delete objects_14.back();
        objects_14.pop_back();
    }
    for (unsigned int index = 0; index < texture_handles_04.size(); ++index)
        g_title_resource_manager.release_title_resource_handle(
            texture_handles_04.at(index));
    texture_handles_04.clear();
}

} // namespace th105
