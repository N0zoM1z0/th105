#include "audio/IndexedSoundEvents.hpp"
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

    if (is_menu_initial_press(ScanEscape, 0, 0, 0)) {
        if (get_session_setup_option() != SESSION_REPLAY_PLAYBACK) {
            dispatch_indexed_event(SystemSoundCancel);
            CMenuBattle *transition = new CMenuBattle(this);
            install_menu_object(transition);
            return BattleFrameContinue;
        }
        return BattleFrameQuit;
    }

    if (get_session_setup_option() == SESSION_REPLAY_PLAYBACK) {
        ReplayStorage *replay = get_replay_storage();
        if (!replay->playback_finished()) {
            do {
                if (battle_phase == BattlePhaseEntrance) {
                    ++frame_counter;
                    run_pipeline_and_transition();
                } else if (battle_phase == BattlePhaseResult) {
                    ++frame_counter;
                    run_info_phase_pipeline();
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
            break;
        }
    } while (++retries < 1);
    return BattleFrameContinue;
}

} // namespace th105
