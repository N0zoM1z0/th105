#include "BattleScenes.hpp"
#include "network/NetworkOwners.hpp"
#include "input/ReplayStorage.hpp"
#include "ui/profile/PlayerSlotRecord.hpp"
#include "input/MenuInputRuntime.hpp"
#include "battle/BattleManagerBase.hpp"

#include "GameMode.hpp"
#include "engine/CriticalSectionWrapper.hpp"
#include "input/Input.hpp"
#include "input/InputSelection.hpp"
#include "ui/scene/SceneTransitionState.hpp"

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
    CriticalSectionWrapper *lock = &input->control_queue_lock;
    lock->enter();
    unsigned value = input->selected_slot->controls.size();
    lock->leave();
    return value;
}

int CBattle::update()
{
    switch (g_scene_renderer->update_frame()) {
    case 1:
        if (get_session_setup_option() == SESSION_REPLAY_PLAYBACK)
            return 2;
        return get_game_mode() != GAME_MODE_STORY ? 3 : 16;
    case 2:
        return 2;
    case 3:
        return 20;
    default:
        return 5;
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
    while (!session->enter_scene(5)) {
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
    while (!session->enter_scene(5)) {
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
        is_menu_initial_press(1, false, false, false) ||
        get_combined_menu_hold_counters()->buttons[1] == 1)
        return 2;

    session->pump_replay_request();
    if (session->peer_scene() != 3) {
        while (session->advance_frame()) {
            int phase = g_scene_renderer->update_frame();
            if (phase > 0 && phase <= 2)
                return 12;
            if (g_scene_renderer->battle_phase == 5) {
                session->save_replay_if_enabled();
                return 12;
            }
        }
        return 15;
    }
    session->save_replay_if_enabled();
    return 12;
}

} // namespace th105
