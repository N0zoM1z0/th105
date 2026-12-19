#include "ui/scene/LoadingWatch.hpp"
#include "network/NetworkOwners.hpp"
#include "input/MenuInputRuntime.hpp"

#include "GameMode.hpp"
#include "input/Input.hpp"
#include "input/InputSelection.hpp"
#include "ui/scene/SceneTransitionState.hpp"

namespace th105 {

unsigned char __cdecl start_async_engine_scene_load(int scene);

struct LoadingPlayer2InputView {
    void configure_session_input_slots(signed char slot_count, signed char game_mode);
    void configure_watch_player(signed char slot, MatchSetup *setup);
};

int CLoadingWatch::update()
{
    CNetworkClient *session = static_cast<CNetworkClient *>(get_network_session());
    ++timer_9c;
    session->pump_replay_request();

    int state = state_a0;
    if (state == 0) {
        if (session->disconnected() ||
            is_menu_initial_press(1, false, false, false) ||
            get_combined_menu_input_counters()[3] == 1)
            return 2;

        if (session->export_setup(get_match_setup())) {
            reinterpret_cast<LoadingPlayer2InputView *>(get_player2_input())
                ->configure_session_input_slots(
                    1, static_cast<signed char>(get_game_mode()));
            reinterpret_cast<LoadingPlayer2InputView *>(get_player2_input())
                ->configure_watch_player(0, get_match_setup());
            start_async_engine_scene_load(3);
            state_a0 = 1;
        }
        return 12;
    }

    if (state == 1) {
        if (get_async_scene_load_request() == 3)
            return 12;
    }
    return 15;
}

} // namespace th105
