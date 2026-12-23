#include "engine/SceneIds.hpp"
#include "battle/GameMode.hpp"
#include "input/InputSelection.hpp"
#include "input/MenuInput.hpp"
#include "ui/select/SelectNetworkScenes.hpp"
#include "network/NetworkOwners.hpp"
#include "input/DirectInputScanCodes.hpp"
#include "engine/ScopedEvent.hpp"

namespace th105 {
template <class Scene>
static __forceinline void enter_network_select(Scene &scene, int previous_scene)
{
    CNetworkBase *session = get_network_session();
    ScopedEventWait event;
    while (!session->enter_scene(SceneSelect)) {
        if (session->disconnected())
            break;
        event.wait();
    }
    session->input = session->local_input;
    scene.CSelect::on_scene_enter(previous_scene);
    scene.pending = 0;
}

void CSelectSV::on_scene_enter(int previous_scene)
{
    enter_network_select(*this, previous_scene);
}

void CSelectCL::on_scene_enter(int previous_scene)
{
    enter_network_select(*this, previous_scene);
}

int CSelectSV::update()
{
    CNetworkBase *session = get_network_session();
    if (session->disconnected() || is_menu_initial_press(ScanEscape, false, false, false))
        return SceneTitle;
    if (pending) {
        if (session->finish_session()) {
            session->send_request_info();
            if (session->export_setup(setup))
                return SceneLoadingSV;
        }
    } else {
        session->publish_input();
        while (session->advance_frame()) {
            inputs[0]->update_player_input_counters_from_raw();
            inputs[1]->update_player_input_counters_from_raw();
            if (update_selection() == SceneLoading) {
                session->import_setup(setup);
                pending = 1;
                break;
            }
        }
    }
    return SceneSelectSV;
}

int CSelectCL::update()
{
    CNetworkBase *session = get_network_session();
    if (get_game_mode() != GAME_MODE_NETWORK_CLIENT ||
        is_menu_initial_press(ScanEscape, false, false, false) || session->disconnected())
        return SceneTitle;
    if (g_direct_input_backend.is_raw_key_down(ScanLeftShift) ||
        g_direct_input_backend.is_raw_key_down(ScanRightShift)) {
        for (int i = 0; i < 9; ++i) {
            if (g_direct_input_backend.is_raw_key_down(i + 2))
                session->update_delay(i);
        }
    }
    if (pending) {
        if (session->finish_session()) {
            session->send_request_info();
            if (session->export_setup(setup))
                return SceneLoadingCL;
        }
    } else {
        session->publish_input();
        while (session->advance_frame()) {
            inputs[0]->update_player_input_counters_from_raw();
            inputs[1]->update_player_input_counters_from_raw();
            if (update_selection() == SceneLoading) {
                session->import_setup(setup);
                pending = 1;
                break;
            }
        }
    }
    return SceneSelectCL;
}

}
