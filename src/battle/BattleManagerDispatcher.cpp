#include "BattleManagerVirtuals.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "BattleController.hpp"
#include "GameMode.hpp"
#include "ui/select/UiSelectionState.hpp"
#include "ui/menu/BattleMenu.hpp"
#include "ui/menu/MenuPractice.hpp"

#include <new>
#include "input/ReplayStorage.hpp"

namespace th105 {

struct CNetworkBase;
CNetworkBase *get_network_session();

void __cdecl install_menu_object(void *object);
int CBattleManager::update_frame()
{
    if (has_ui_selection_state_changed())
        return scene_result;

    if (get_network_session() != 0) {
        if (is_menu_initial_press(1, false, false, false)) {
            dispatch_indexed_event(0x29);
            return 1;
        }
    } else if (is_menu_initial_press(1, false, false, false)) {
        dispatch_indexed_event(0x29);
        if (get_session_setup_option() == SESSION_REPLAY_PLAYBACK)
            return 2;

        void *menu;
        if (get_game_mode() == GAME_MODE_PRACTICE)
            menu = new CMenuPractice(this);
        else
            menu = new CMenuBattle(this);
        install_menu_object(menu);
        return 0;
    }

    if (get_session_setup_option() == SESSION_REPLAY_PLAYBACK) {
        ReplayStorage *input = get_player2_input();
        if (input->playback_finished())
            return 2;
        if (is_menu_initial_press(1, false, false, false))
            return 2;
    }

    ++frame_counter;
    switch (battle_phase) {
    case 0: return run_pipeline_and_transition();
    case 1: return run_reset_pipeline();
    case 2: return run_full_pipeline();
    case 3: return run_120_frame_pipeline();
    case 4: return run_180_frame_pipeline();
    case 5: return run_info_phase_pipeline();
    case 6: return constant_one();
    default: return 0;
    }
}

} // namespace th105
