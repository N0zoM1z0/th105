#include "BattleController.hpp"
#include "battle/BattlePhaseBlock.hpp"
#include "BattleManagerStory.hpp"
#include "BattleManagerBase.hpp"

namespace th105 {

void CBattleManagerStory::render_battle()
{
    CBattleManagerBase::render_battle();
    int phase = battle_phase;
    if (phase == BattlePhaseEntrance || phase == BattlePhaseResult || phase == BattlePhaseEndMenu) {
        g_battle_phase_block->render_scenario();
    }
}

} // namespace th105
