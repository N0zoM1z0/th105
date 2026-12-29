#include "SelectScenario.hpp"

namespace th105 {

CSelectScenario::~CSelectScenario()
{
    g_title_resource_manager.release_title_resource_handle(stand_texture);
    g_title_resource_manager.release_title_resource_handle(clear_badge_texture);
    g_title_resource_manager.release_title_resource_handle(backdrop_texture);
    g_title_resource_manager.release_title_resource_handle(scenario_name_texture);
    scenario_design.virtual_cleanup();
}

} // namespace th105
