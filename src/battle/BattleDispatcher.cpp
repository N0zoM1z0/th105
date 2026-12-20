#include "BattleController.hpp"
#include "battle/GameMode.hpp"
#include "ui/menu/BattleMenu.hpp"
#include "BattleManagerStory.hpp"

#include <new>
#include "input/ReplayStorage.hpp"

namespace th105 {

int CBattleManagerStory::update_frame()
{
    if (has_ui_selection_state_changed()) {
        return scene_result;
    }

    if (is_menu_initial_press(1, 0, 0, 0)) {
        if (get_session_setup_option() != SESSION_REPLAY_PLAYBACK) {
            dispatch_indexed_event(0x29);
            CMenuBattle *transition = new CMenuBattle(this);
            install_menu_object(transition);
            return 0;
        }
        return 2;
    }

    if (get_session_setup_option() == SESSION_REPLAY_PLAYBACK) {
        ReplayStorage *input = get_player2_input();
        if (!input->playback_finished()) {
            do {
                if (battle_phase == 0) {
                    ++frame_counter;
                    run_pipeline_and_transition();
                } else if (battle_phase == 5) {
                    ++frame_counter;
                    run_info_phase_pipeline();
                } else {
                    goto dispatch_once;
                }
                input = get_player2_input();
            } while (!input->playback_finished());
        }
        return 2;
    }

dispatch_once:
    int retries = 0;
    do {
        ++frame_counter;
        switch (battle_phase) {
        case 0: return run_pipeline_and_transition();
        case 1: return run_reset_pipeline();
        case 2: return run_full_pipeline();
        case 3: return run_120_frame_pipeline();
        case 4: return run_180_frame_pipeline();
        case 5: return run_info_phase_pipeline();
        case 6: return constant_one();
        default: break;
        }
    } while (++retries < 1);
    return 0;
}

} // namespace th105
