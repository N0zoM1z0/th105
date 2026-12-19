#include "battle/BattleScenes.hpp"
#include "battle/BattleManagerBase.hpp"
#include "input/InputSelection.hpp"
#include "input/InputCluster.hpp"
#include "input/InputManager.hpp"
#include "ui/select/UiSelectionState.hpp"
#include "network/NetworkOwners.hpp"

namespace th105 {

int CBattleSV::update()
{
    CNetworkBase *session=get_network_session();
    if(session->disconnected())return 2;
    if(!has_ui_selection_state_changed() && g_scene_renderer->battle_phase!=5) {
        local_input->update_player_input_counters_from_raw();
        session->publish_input();
        if(session->peer_scene()!=3) {
            while(session->advance_frame()) {
                switch(g_scene_renderer->update_frame()) {
                case 1:
                    session->mark_replay_end();
                    return 8;
                }
            }
            session->flush_replay_values();
        } else {
            if(!session->replay_end)session->replay_end=session->replay_values.size();
            return 8;
        }
    } else {
        if(!session->replay_end)session->replay_end=session->replay_values.size();
        switch(g_scene_renderer->update_frame()) {
        case 1:return 8;
        }
    }
    return 13;
}

int CBattleCL::update()
{
    CNetworkBase *session=get_network_session();
    if(session->disconnected())return 2;
    if(!has_ui_selection_state_changed() && g_scene_renderer->battle_phase!=5) {
        local_input->update_player_input_counters_from_raw();
        session->publish_input();
        if(session->peer_scene()!=3) {
            while(session->advance_frame()) {
                switch(g_scene_renderer->update_frame()) {
                case 1:
                    session->mark_replay_end();
                    return 9;
                }
            }
            session->flush_replay_values();
        } else {
            if(!session->replay_end)session->replay_end=session->replay_values.size();
            return 9;
        }
    } else {
        if(!session->replay_end)session->replay_end=session->replay_values.size();
        switch(g_scene_renderer->update_frame()) {
        case 1:
            get_combined_menu_input()->reset_counters();
            return 8;
        }
    }
    return 14;
}
}
