#include "battle/collision/Collision.hpp"
#include "battle/info/InfoManager.hpp"
#include "battle/BattleCamera.hpp"
#include "battle/BattleManagerBase.hpp"
#include "battle/fighter/FighterPhaseContext.hpp"

namespace th105 {

void CBattleManagerBase::run_fighter_action_phase()
{
    run_active_character_and_owned_object_callbacks(g_fighter_phase_context);
}

void CBattleManagerBase::run_fighter_physics_phase()
{
    commit_fighter_physics_status_timers(g_fighter_phase_context);
}

void CBattleManagerBase::finish_frame()
{
    update_presentation();
    round_start_request = 0;

    g_info_manager->update_info();

    g_battle_camera.compute_target();
    g_battle_camera.follow_target();
}

} // namespace th105
