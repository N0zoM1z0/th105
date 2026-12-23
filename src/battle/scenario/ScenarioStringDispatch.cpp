#include "battle/StoryScenario.hpp"

namespace th105 {

unsigned char StoryScenario::select_script_label(std::string label)
{
    return script.select_label(std::string(label, 0, -1));
}

} // namespace th105
