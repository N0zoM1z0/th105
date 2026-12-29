#include "ScenarioData.hpp"

namespace th105 {

bool CScenarioData::load_story_page(const char *path)
{
    actors.clear();
    reset_runtime_state();
    story_result.hide_and_reset();
    return script.load(path, 0);
}

} // namespace th105
