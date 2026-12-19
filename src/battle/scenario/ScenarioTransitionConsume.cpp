#include "battle/BattlePhaseBlock.hpp"

namespace th105 {

int BattlePhaseBlock::consume_transition_code()
{
    int value = transition_codes.front();
    transition_codes.erase(transition_codes.begin());
    return value;
}

} // namespace th105
