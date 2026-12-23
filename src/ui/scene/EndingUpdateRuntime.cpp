#include "input/InputButtonIndex.hpp"
#include "engine/SceneIds.hpp"
#include "Ending.hpp"
#include "ui/menu/MenuContinueEnd.hpp"
#include "audio/BgmTransition.hpp"
#include "battle/BattlePhaseBlock.hpp"
#include "input/MenuInputRuntime.hpp"
#include "ui/select/UiMenuStackControl.hpp"
#include "input/DirectInputScanCodes.hpp"
#include "ui/menu/MenuSceneData.hpp"

namespace th105 {

int Ending::update()
{
    if (cluster.ending_fade_out_requested && cluster.ending_alpha < 0xff)
        cluster.ending_alpha += 15;

    if (has_menu_above_suspended())
        return g_scene_mode == SceneNoRequest ? SceneEnding : SceneTitle;

    if (cluster.ending_script_active) {
        if (!g_battle_phase_block->run_scenario_step())
            cluster.ending_script_active = 0;
        if (g_battle_phase_block->script.staff_roll_requested)
            cluster.staff_roll_active = 1;
    }

    if (cluster.staff_roll_active) {
        if (!cluster.advance_timeline())
            cluster.staff_roll_active = 0;
        if (cluster.notify_fired && cluster.ending_script_active)
            g_battle_phase_block->script.command_dispatch_paused = 0;
    }

    if (!cluster.ending_script_active) {
        if (get_combined_menu_hold_counters()->buttons[InputButtonC] == 1 ||
            is_menu_initial_press(ScanEscape, false, false, false)) {
            cluster.ending_fade_out_requested = 1;
            if (cluster.staff_roll_active)
                fade_bgm(1000, 0);
            install_menu_object(new CMenuEnd(0));
        }
    }
    return SceneEnding;
}

} // namespace th105
