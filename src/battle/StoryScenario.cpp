#include "StoryScenario.hpp"

namespace th105 {

signed char StoryScenario::run_scenario_step()
{
    return script.update();
}

void StoryScenario::render_scenario()
{
    script.render();
}

} // namespace th105
