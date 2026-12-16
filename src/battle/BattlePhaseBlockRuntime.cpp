#include "BattlePhaseBlock.hpp"

namespace th105 {

signed char BattlePhaseBlock::run_scenario_step()
{
    return script_068.update();
}

void BattlePhaseBlock::render_scenario()
{
    script_068.render();
}

} // namespace th105
