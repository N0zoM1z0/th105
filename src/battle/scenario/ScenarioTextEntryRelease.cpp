#include "ScenarioData.hpp"
#include "ui/scene/Title.hpp"

namespace th105 {

ScenarioTextEntryDC::~ScenarioTextEntryDC()
{
    g_title_resource_manager.release_title_resource_handle(resource_handle);
}

} // namespace th105
