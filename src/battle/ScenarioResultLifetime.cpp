#include "ScenarioData.hpp"
#include "ui/Title.hpp"

namespace th105 {

ScenarioResultResource::~ScenarioResultResource()
{
    g_title_resource_manager.release_title_resource_handle(texture_058);
    design_008.virtual_cleanup();
}

} // namespace th105
