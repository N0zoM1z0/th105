#include "ScenarioData.hpp"

namespace th105 {

bool CScenarioData::load_story_page(const char *path)
{
    text_entries.clear();
    reset_runtime_state();
    result_resources.hide_and_reset();
    return script.load(path, 0);
}

} // namespace th105
