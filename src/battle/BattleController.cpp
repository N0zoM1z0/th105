#include "BattleController.hpp"
#include "battle/StoryScenario.hpp"
#include "BattleManagerStory.hpp"
#include "BattleManagerBase.hpp"

namespace th105 {

void CBattleManagerStory::render_battle()
{
    CBattleManagerBase::render_battle();
    int phase = battle_phase;
    if (phase == BattlePhaseEntrance || phase == BattlePhaseResult || phase == BattlePhaseEndMenu) {
        g_story_scenario->render_scenario();
    }
}

} // namespace th105
