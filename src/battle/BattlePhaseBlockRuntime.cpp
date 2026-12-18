#include "BattlePhaseBlock.hpp"

namespace th105 {

signed char BattlePhaseBlock::run_scenario_step()
{
    return script.update();
}

void BattlePhaseBlock::render_scenario()
{
    script.render();
}

} // namespace th105
