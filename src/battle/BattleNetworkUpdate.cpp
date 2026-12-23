#include "engine/SceneIds.hpp"
#include "battle/BattleScenes.hpp"
#include "battle/BattleManagerBase.hpp"
#include "input/InputSelection.hpp"
#include "input/InputCluster.hpp"
#include "input/InputManager.hpp"
#include "ui/select/UiMenuStackControl.hpp"
#include "network/NetworkOwners.hpp"

namespace th105 {

int CBattleSV::update()
{
    CNetworkBase *session = get_network_session();
    if (session->disconnected())
        return SceneTitle;
    if (!has_menu_above_suspended() && g_scene_renderer->battle_phase != BattlePhaseResult) {
        local_input->update_player_input_counters_from_raw();
        session->publish_input();
        if (session->peer_scene() != SceneSelect) {
            while (session->advance_frame()) {
                switch (g_scene_renderer->update_frame()) {
                case BattleFrameLeave:
                    session->mark_replay_end();
                    return SceneSelectSV;
                }
            }
            session->flush_replay_values();
        } else {
            if (!session->replay_end)
                session->replay_end = session->replay_values.size();
            return SceneSelectSV;
        }
    } else {
        if (!session->replay_end)
            session->replay_end = session->replay_values.size();
        switch (g_scene_renderer->update_frame()) {
        case BattleFrameLeave:
            return SceneSelectSV;
        }
    }
    return SceneBattleSV;
}

int CBattleCL::update()
{
    CNetworkBase *session = get_network_session();
    if (session->disconnected())
        return SceneTitle;
    if (!has_menu_above_suspended() && g_scene_renderer->battle_phase != BattlePhaseResult) {
        local_input->update_player_input_counters_from_raw();
        session->publish_input();
        if (session->peer_scene() != SceneSelect) {
            while (session->advance_frame()) {
                switch (g_scene_renderer->update_frame()) {
                case BattleFrameLeave:
                    session->mark_replay_end();
                    return SceneSelectCL;
                }
            }
            session->flush_replay_values();
        } else {
            if (!session->replay_end)
                session->replay_end = session->replay_values.size();
            return SceneSelectCL;
        }
    } else {
        if (!session->replay_end)
            session->replay_end = session->replay_values.size();
        switch (g_scene_renderer->update_frame()) {
        case BattleFrameLeave:
            get_combined_menu_input()->reset_counters();
            return SceneSelectSV;
        }
    }
    return SceneBattleCL;
}
}
