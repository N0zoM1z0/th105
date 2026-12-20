#include "ScenarioData.hpp"
#include "ui/scene/Title.hpp"

namespace th105 {

ScenarioResultResource::~ScenarioResultResource()
{
    g_title_resource_manager.release_title_resource_handle(rank_font_texture);
    result_design.virtual_cleanup();
}

} // namespace th105
