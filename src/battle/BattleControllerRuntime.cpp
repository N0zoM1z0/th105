#include "BattleController.hpp"
#include "battle/BattlePhaseBlock.hpp"
#include "BattleManagerStory.hpp"
#include "BattleManagerBase.hpp"

namespace th105 {

void CBattleManagerStory::render_battle()
{
    CBattleManagerBase::render_battle();
    int phase = battle_phase;
    if (phase == 0 || phase == 5 || phase == 6) {
        g_battle_phase_block->render_scenario();
    }
}

} // namespace th105
