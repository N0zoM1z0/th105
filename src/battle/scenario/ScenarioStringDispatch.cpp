#include "battle/BattlePhaseBlock.hpp"

namespace th105 {

unsigned char BattlePhaseBlock::select_script_label(std::string label)
{
    return script.select_label(std::string(label, 0, -1));
}

} // namespace th105
