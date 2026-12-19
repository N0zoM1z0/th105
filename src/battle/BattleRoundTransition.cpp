#include <string>
#include "battle/info/InfoManager.hpp"
#include "battle/BattlePhaseBlock.hpp"
#include "battle/BattleController.hpp"
#include "battle/BattleManagerStory.hpp"
#include "battle/collision/Collision.hpp"
#include "battle/scenario/ScenarioTransition.hpp"
#include "battle/info/InfoManager.hpp"

#include "ui/menu/MenuContinueEnd.hpp"
#include <new>

namespace th105 {

void __fastcall reset_fighter_round_counters(Character *fighter);

extern unsigned char g_battle_stage;
unsigned char __cdecl start_async_engine_scene_load(int scene);
void __cdecl install_menu_object(void *object);

void CBattleManagerStory::enter_battle_phase(int phase)
{
    battle_phase = phase;
    switch (phase) {
    case 0:
        outcome_band = 0;
        tally_second = 0;
        tally_third = 0;
        transition_flag = 0;
        fighters[0]->attack_state.round_damage = 0;
        break;
    case 1:
        reset_fighter_round_counters(fighters[0]);
        reset_fighter_round_counters(fighters[1]);
        info_manager->publish_transition_effect(13);
        info_manager->publish_transition_effect_at(480.0f);
        break;
    case 2:
        fighters[0]->phase_ready = 0;
        fighters[1]->phase_ready = 0;
        break;
    case 3:
        fighters[0]->phase_ready = fighters[0]->defeated == 0;
        fighters[1]->phase_ready = fighters[1]->defeated == 0;
        mode_90 = 0;
        if (fighters[1]->defeated != 0) {
            mode_90 = reinterpret_cast<ScenarioTransitionView *>(
                g_battle_phase_block)->consume_transition_code();
            switch (static_cast<signed char>(mode_90)) {
            case 0:
                info_manager->publish_transition_effect(22);
                break;
            case 1:
                info_manager->publish_transition_effect(18);
                break;
            case 2:
                info_manager->publish_transition_effect(17);
                break;
            }
        } else if (fighters[0]->defeated != 0) {
            info_manager->publish_transition_effect(22);
        }
        break;
    case 4:
        if (fighters[0]->lost_match == 0 &&
            g_battle_phase_block != 0 &&
            *(reinterpret_cast<signed char *>(g_battle_phase_block) + 0x594) <
                *(reinterpret_cast<signed char *>(g_battle_phase_block) + 0x595)) {
            start_async_engine_scene_load(4);
        }
        info_manager->publish_transition_effect(17);
        break;
    case 5:
        if (fighters[0]->lost_match != 0) {
            if (g_battle_stage == 6) {
                enter_battle_phase(6);
                break;
            }
            reinterpret_cast<ScenarioTransitionView *>(g_battle_phase_block)
                ->dispatch_owned_string(std::string("Lose"));
        } else {
            reinterpret_cast<ScenarioTransitionView *>(g_battle_phase_block)
                ->dispatch_owned_string(std::string("Win"));
        }
        break;
    case 6:
        if (remaining_continues > 0) {
            install_menu_object(new CMenuContinue(this));
        } else {
            install_menu_object(new CMenuEnd(this));
        }
        break;
    }
    frame_counter = 0;
}

} // namespace th105
