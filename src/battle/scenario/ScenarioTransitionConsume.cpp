#include "battle/StoryScenario.hpp"

namespace th105 {

int StoryScenario::consume_transition_code()
{
    int code = remaining_round_transition_codes.front();
    remaining_round_transition_codes.erase(remaining_round_transition_codes.begin());
    return code;
}

} // namespace th105
