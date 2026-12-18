#include "battle/scenario/ScenarioTransition.hpp"
#include "battle/scenario/ScenarioData.hpp"

namespace th105 {

unsigned char ScenarioTransitionView::dispatch_owned_string(
    std::string value)
{
    return reinterpret_cast<CScenarioData *>(
        reinterpret_cast<unsigned char *>(this) + 0x68)
        ->select_label(std::string(value, 0, static_cast<unsigned int>(-1)));
}

} // namespace th105
