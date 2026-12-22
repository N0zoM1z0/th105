#include "input/InputButtonIndex.hpp"
#include "engine/SceneIds.hpp"
#include "ui/scene/LoadingWatch.hpp"
#include "network/NetworkOwners.hpp"
#include "input/ReplayStorage.hpp"
#include "input/MenuInputRuntime.hpp"

#include "GameMode.hpp"
#include "input/Input.hpp"
#include "input/InputSelection.hpp"
#include "ui/scene/SceneTransitionState.hpp"
#include "input/DirectInputScanCodes.hpp"

namespace th105 {

unsigned char __cdecl start_async_engine_scene_load(int scene);

int CLoadingWatch::update()
{
    CNetworkClient *session = static_cast<CNetworkClient *>(get_network_session());
    ++frame;
    session->pump_replay_request();

    int state = load_started;
    if (state == 0) {
        if (session->disconnected() ||
            is_menu_initial_press(ScanEscape, false, false, false) ||
            get_combined_menu_hold_counters()->buttons[InputButtonB] == 1)
            return SceneTitle;

        if (session->export_setup(get_match_setup())) {
            get_player2_input()->reset_slots(
                1, static_cast<signed char>(get_game_mode()));
            get_player2_input()->configure_watch_player(0, get_match_setup());
            start_async_engine_scene_load(SceneLoadMatch);
            load_started = 1;
        }
        return SceneLoadingWatch;
    }

    if (state == 1) {
        if (get_async_scene_load_request() == SceneLoadMatch)
            return SceneLoadingWatch;
    }
    return SceneBattleWatch;
}

} // namespace th105
