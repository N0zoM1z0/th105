#include "BattleController.hpp"
#include "battle/BattlePhaseBlock.hpp"
#include "BattleManagerStory.hpp"
#include "BattleManagerBase.hpp"

namespace th105 {

void CBattleManagerStory::render()
{
    reinterpret_cast<CBattleManagerBase *>(this)->CBattleManagerBase::render_battle();
    int phase = phase_88;
    if (phase == 0 || phase == 5 || phase == 6) {
        g_battle_phase_block->render_scenario();
    }
}

} // namespace th105
