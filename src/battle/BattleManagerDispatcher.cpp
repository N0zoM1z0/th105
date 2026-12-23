#include "BattleManagerVirtuals.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "BattleController.hpp"
#include "GameMode.hpp"
#include "ui/select/UiMenuStackControl.hpp"
#include "ui/menu/BattleMenu.hpp"
#include "ui/menu/MenuPractice.hpp"

#include <new>
#include "input/ReplayStorage.hpp"
#include "input/DirectInputScanCodes.hpp"
#include "battle/GameMode.hpp"
#include "ui/scene/SceneMenus.hpp"

namespace th105 {

struct CNetworkBase;

int CBattleManager::update_frame()
{
    if (has_menu_above_suspended())
        return scene_result;

    if (get_network_session() != 0) {
        if (is_menu_initial_press(ScanEscape, false, false, false)) {
            dispatch_indexed_event(SystemSoundCancel);
            return BattleFrameLeave;
        }
    } else if (is_menu_initial_press(ScanEscape, false, false, false)) {
        dispatch_indexed_event(SystemSoundCancel);
        if (get_session_setup_option() == SESSION_REPLAY_PLAYBACK)
            return BattleFrameQuit;

        void *menu;
        if (get_game_mode() == GAME_MODE_PRACTICE)
            menu = new CMenuPractice(this);
        else
            menu = new CMenuBattle(this);
        install_menu_object(menu);
        return BattleFrameContinue;
    }

    if (get_session_setup_option() == SESSION_REPLAY_PLAYBACK) {
        ReplayStorage *replay = get_replay_storage();
        if (replay->playback_finished())
            return BattleFrameQuit;
        if (is_menu_initial_press(ScanEscape, false, false, false))
            return BattleFrameQuit;
    }

    ++frame_counter;
    switch (battle_phase) {
    case BattlePhaseEntrance:
        return run_pipeline_and_transition();
    case BattlePhaseRoundIntro:
        return run_reset_pipeline();
    case BattlePhaseFight:
        return run_full_pipeline();
    case BattlePhaseKnockout:
        return run_120_frame_pipeline();
    case BattlePhaseMatchEnd:
        return run_180_frame_pipeline();
    case BattlePhaseResult:
        return run_info_phase_pipeline();
    case BattlePhaseEndMenu:
        return constant_one();
    default:
        return BattleFrameContinue;
    }
}

} // namespace th105
