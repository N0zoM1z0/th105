#include "battle/effects/EffectObjectHierarchy.hpp"
#include "BattleManagerArcade.hpp"
#include "battle/CardRewards.hpp"
#include "battle/info/InfoManager.hpp"
#include "ui/menu/MenuContinueEnd.hpp"

#include <new>
#include "ui/scene/UiSceneStateFacades.hpp"

namespace th105 {

void CBattleManagerArcade::enter_battle_phase(int phase)
{
    battle_phase = phase;

    switch (phase) {
    case BattlePhaseMatchEnd:
        g_info_manager->publish_transition_effect(InfoEffectObject::MatchKnockoutBanner);
        if (fighters[1]->lost_match != 0) {
            preload_next_opponent();
            if (fighters[1]->round_marks != 0)
                g_card_reward_rolls += 1;
            else
                g_card_reward_rolls += 2;
        }
        break;
    case BattlePhaseEndMenu:
        install_menu_object(new CMenuEnd(this));
        break;
    default:
        CBattleManager::enter_battle_phase(phase);
        break;
    }

    frame_counter = 0;
}

} // namespace th105
