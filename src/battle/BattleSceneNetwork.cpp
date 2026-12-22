#include "input/InputButtonIndex.hpp"
#include "engine/SceneIds.hpp"
#include "BattleScenes.hpp"
#include "network/NetworkOwners.hpp"
#include "input/ReplayStorage.hpp"
#include "ui/profile/PlayerSlotRecord.hpp"
#include "input/MenuInputRuntime.hpp"
#include "battle/BattleManagerBase.hpp"

#include "GameMode.hpp"
#include "engine/CCriticalSection.hpp"
#include "input/Input.hpp"
#include "input/InputSelection.hpp"
#include "ui/scene/SceneTransitionState.hpp"
#include "input/DirectInputScanCodes.hpp"

namespace th105 {

extern "C" __declspec(dllimport) void *__stdcall CreateEventA(void *, int, int, const char *);
extern "C" __declspec(dllimport) unsigned __stdcall WaitForSingleObject(void *, unsigned);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);
extern "C" void __cdecl clear_menu_objects();

struct SceneEventWait {
    void *handle;
    unsigned wait_ms;
    SceneEventWait() : handle(CreateEventA(0, 0, 0, 0)), wait_ms(0x10) {}
    ~SceneEventWait() { CloseHandle(handle); }
    void wait() { WaitForSingleObject(handle, wait_ms); }
};

// The control words a watcher has buffered.
static unsigned watch_buffered_control_count()
{
    ReplayStorage *input = get_player2_input();
    CCriticalSection *lock = &input->control_queue_lock;
    lock->enter();
    unsigned value = input->selected_slot->controls.size();
    lock->leave();
    return value;
}

int CBattle::update()
{
    switch (g_scene_renderer->update_frame()) {
    case BattleFrameLeave:
        if (get_session_setup_option() == SESSION_REPLAY_PLAYBACK)
            return SceneTitle;
        return get_game_mode() != GAME_MODE_STORY ? SceneSelect : SceneSelectScenario;
    case BattleFrameQuit:
        return SceneTitle;
    case BattleFrameEnding:
        return SceneEnding;
    default:
        return SceneBattle;
    }
}

void CBattle::on_scene_exit(int)
{
    clear_menu_objects();
    start_scene_fade_out(0, 0);
}

void CBattleSV::on_scene_enter(int)
{
    CNetworkBase *session = get_network_session();
    SceneEventWait event;
    while (!session->enter_scene(SceneBattle)) {
        if (session->disconnected())
            break;
        event.wait();
    }
    local_input = get_player_slot_record(0)->input_link.manager;
}

void CBattleCL::on_scene_enter(int)
{
    CNetworkBase *session = get_network_session();
    SceneEventWait event;
    while (!session->enter_scene(SceneBattle)) {
        if (session->disconnected())
            break;
        event.wait();
    }
    local_input = get_player_slot_record(0)->input_link.manager;
}

void CBattleWatch::on_scene_enter(int)
{
    CNetworkClient *session = static_cast<CNetworkClient *>(get_network_session());
    SceneEventWait event;
    unsigned buffered_controls = watch_buffered_control_count();
    if (buffered_controls < 5) {
        do {
            session->pump_replay_request();
            if (session->disconnected())
                break;
            event.wait();
            buffered_controls = watch_buffered_control_count();
        } while (buffered_controls < 5);
    }
}

int CBattleWatch::update()
{
    CNetworkClient *session = static_cast<CNetworkClient *>(get_network_session());
    if (session->disconnected() ||
        is_menu_initial_press(ScanEscape, false, false, false) ||
        get_combined_menu_hold_counters()->buttons[InputButtonB] == 1)
        return SceneTitle;

    session->pump_replay_request();
    if (session->peer_scene() != SceneSelect) {
        while (session->advance_frame()) {
            int phase = g_scene_renderer->update_frame();
            if (phase > BattleFrameContinue && phase <= BattleFrameQuit)
                return SceneLoadingWatch;
            if (g_scene_renderer->battle_phase == BattlePhaseResult) {
                session->save_replay_if_enabled();
                return SceneLoadingWatch;
            }
        }
        return SceneBattleWatch;
    }
    session->save_replay_if_enabled();
    return SceneLoadingWatch;
}

} // namespace th105
