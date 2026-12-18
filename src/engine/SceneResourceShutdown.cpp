#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string>
#include <stddef.h>
#include "ui/scene/Title.hpp"
#include "ui/CommonSpellResources.hpp"
#include "ui/profile/PlayerSlotRecord.hpp"
#include "ui/profile/ProfileUiInfrastructure.hpp"
#include "ui/scene/SceneTransitionState.hpp"
#include "config/GameConfig.hpp"
#include "config/ScoreData.hpp"
#include "battle/BattleBaseEffectLifetime.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "audio/WaveService.hpp"
#include "network/NetworkSessionShutdown.hpp"
#include "D3DBackend.hpp"

namespace th105 {
void __cdecl destroy_shared_battle_runtime();
extern HWND g_main_window;
void __cdecl shutdown_scene_resources()
{
    g_async_scene_thread.set_priority(0);
    g_async_scene_thread.wait_for_exit();
    g_score_data.persist_42d3f0();
    if (g_network_session) {
        NetworkWinsockState314CtorView *socket = &g_network_session->socket_3b4;
        CNetworkBase *session = g_network_session;
        socket->shutdown_412fd0();
        g_title_resource_manager.release_title_resource_handle(session->texture);
        if (g_network_session) {
            delete g_network_session;
            g_network_session = 0;
        }
    }
    destroy_shared_battle_runtime();
    shutdown_profile_ui();
    g_bootstrap_deck_refresh.clear_common_resources();
    shutdown_scene_auxiliary();
    g_player_slot_records[0].cleanup();
    g_player_slot_records[1].cleanup();
    for (int i=0;i<128;++i)
        g_wave_service_lifetime.release_handle(g_indexed_event_handles[i]);
    g_game_config.flag_70 = g_d3d_backend.presentation.windowed == 0;
    if (g_game_config.flag_70)
        SendMessageA(g_main_window, WM_SYSKEYDOWN, VK_RETURN, 0);
    g_game_config.profile_paths_00[0] = g_player_slot_records[0].string_098;
    g_game_config.profile_paths_00[1] = g_player_slot_records[1].string_098;
    g_game_config.save_427390();
}
}
