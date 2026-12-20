#include "Ending.hpp"
#include "ui/menu/MenuContinueEnd.hpp"
#include "audio/BgmTransition.hpp"
#include "battle/BattlePhaseBlock.hpp"
#include "input/MenuInputRuntime.hpp"
#include "ui/select/UiSelectionState.hpp"

namespace th105 {

extern "C" int g_scene_mode;

int Ending::update()
{
    if (cluster.flag_92 && cluster.ending_alpha < 0xff)
        cluster.ending_alpha += 15;

    if (has_ui_selection_state_changed())
        return g_scene_mode == 22 ? 20 : 2;

    if (cluster.flag_91) {
        if (!g_battle_phase_block->run_scenario_step())
            cluster.flag_91 = 0;
        if (g_battle_phase_block->script.field_514)
            cluster.flag_90 = 1;
    }

    if (cluster.flag_90) {
        if (!cluster.update_451400())
            cluster.flag_90 = 0;
        if (cluster.field_8c && cluster.flag_91)
            g_battle_phase_block->script.state_50c = 0;
    }

    if (!cluster.flag_91) {
        if (get_combined_menu_hold_counters()->buttons[2] == 1 ||
            is_menu_initial_press(1, false, false, false)) {
            cluster.flag_92 = 1;
            if (cluster.flag_90)
                fade_bgm(1000, 0);
            install_menu_object(new CMenuEnd(0));
        }
    }
    return 20;
}

} // namespace th105
