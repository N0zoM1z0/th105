#include "Ending.hpp"
#include "audio/BgmTransition.hpp"
#include "battle/BattlePhaseBlock.hpp"
#include "input/MenuInputRuntime.hpp"
#include "ui/UiSelectionState.hpp"

namespace th105 {

extern "C" int g_scene_mode;

struct CMenuEndDispatchView {
    unsigned char storage_00[0x44];
    explicit CMenuEndDispatchView(void *owner);
};

int Ending::update()
{
    if (cluster_04.flag_92 && cluster_04.ending_alpha_93 < 0xff)
        cluster_04.ending_alpha_93 += 15;

    if (has_ui_selection_state_changed())
        return g_scene_mode == 22 ? 20 : 2;

    if (cluster_04.flag_91) {
        if (!g_battle_phase_block->run_scenario_step())
            cluster_04.flag_91 = 0;
        if (g_battle_phase_block->script_068.field_514)
            cluster_04.flag_90 = 1;
    }

    if (cluster_04.flag_90) {
        if (!cluster_04.update_451400())
            cluster_04.flag_90 = 0;
        if (cluster_04.field_8c && cluster_04.flag_91)
            g_battle_phase_block->script_068.state_50c = 0;
    }

    if (!cluster_04.flag_91) {
        if (get_combined_menu_input_counters()[4] == 1 ||
            is_menu_initial_press(1, false, false, false)) {
            cluster_04.flag_92 = 1;
            if (cluster_04.flag_90)
                fade_bgm(1000, 0);
            install_menu_object(new CMenuEndDispatchView(0));
        }
    }
    return 20;
}

} // namespace th105
