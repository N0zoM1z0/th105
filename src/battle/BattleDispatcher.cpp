#include "audio/SystemSounds.hpp"
#include "BattleController.hpp"
#include "battle/GameMode.hpp"
#include "ui/menu/BattleMenu.hpp"
#include "BattleManagerStory.hpp"

#include <new>
#include "input/ReplayStorage.hpp"
#include "input/DirectInputScanCodes.hpp"

namespace th105 {

int CBattleManagerStory::update_frame()
{
    if (has_menu_above_suspended()) {
        return scene_result;
    }

    if (is_menu_initial_press(ScanEscape, false, false, false)) {
        if (get_session_replay_option() != SESSION_REPLAY_PLAYBACK) {
            play_system_sound(SystemSoundCancel);
            CMenuBattle *transition = new CMenuBattle(this);
            install_menu_object(transition);
            return BattleFrameContinue;
        }
        return BattleFrameQuit;
    }

    if (get_session_replay_option() == SESSION_REPLAY_PLAYBACK) {
        ReplayStorage *replay = get_replay_storage();
        if (!replay->playback_finished()) {
            do {
                if (battle_phase == BattlePhaseEntrance) {
                    ++frame_counter;
                    update_entrance();
                } else if (battle_phase == BattlePhaseResult) {
                    ++frame_counter;
                    update_result();
                } else {
                    goto dispatch_once;
                }
                replay = get_replay_storage();
            } while (!replay->playback_finished());
        }
        return BattleFrameQuit;
    }

dispatch_once:
    int retries = 0;
    do {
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
            break;
        }
    } while (++retries < 1);
    return BattleFrameContinue;
}

} // namespace th105
