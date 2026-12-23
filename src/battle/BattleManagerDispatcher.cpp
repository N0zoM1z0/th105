#include "BattleManagerVirtuals.hpp"
#include "audio/SystemSounds.hpp"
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
            play_system_sound(SystemSoundCancel);
            return BattleFrameLeave;
        }
    } else if (is_menu_initial_press(ScanEscape, false, false, false)) {
        play_system_sound(SystemSoundCancel);
        if (get_session_replay_option() == SESSION_REPLAY_PLAYBACK)
            return BattleFrameQuit;

        void *menu;
        if (get_game_mode() == GAME_MODE_PRACTICE)
            menu = new CMenuPractice(this);
        else
            menu = new CMenuBattle(this);
        install_menu_object(menu);
        return BattleFrameContinue;
    }

    if (get_session_replay_option() == SESSION_REPLAY_PLAYBACK) {
        ReplayStorage *replay = get_replay_storage();
        if (replay->playback_finished())
            return BattleFrameQuit;
        if (is_menu_initial_press(ScanEscape, false, false, false))
            return BattleFrameQuit;
    }

    ++frame_counter;
    switch (battle_phase) {
    case BattlePhaseEntrance:
        return update_entrance();
    case BattlePhaseRoundIntro:
        return update_round_intro();
    case BattlePhaseFight:
        return update_fight();
    case BattlePhaseKnockout:
        return update_knockout();
    case BattlePhaseMatchEnd:
        return update_match_end();
    case BattlePhaseResult:
        return update_result();
    case BattlePhaseEndMenu:
        return update_end_menu();
    default:
        return BattleFrameContinue;
    }
}

} // namespace th105
