#include "SelectScenario.hpp"
#include "ui/design/DesignObjects.hpp"
#include "engine/RenderModeManager.hpp"
#include "config/ScoreData.hpp"

#include <math.h>

namespace th105 {

static const unsigned int ScenarioDesignBeforeScenarioList = 501;

bool CSelectScenario::render()
{
    if (!g_render_mode_manager.begin_frame())
        return false;

    g_render_mode_manager.set_sampler_filter(D3DFilterLinear);
    g_render_mode_manager.prepare_frame();
    backdrop.render(0.0f, 0.0f);
    stand_image.render(0.0f, 0.0f);
    scenario_design.render_through(ScenarioDesignBeforeScenarioList);

    for (int item = 0; item < 7; ++item) {
        unsigned int scenario_index =
            (scenario_count + item - 3 + scenario_cursor.selection) %
            scenario_count;
        float offset = static_cast<float>(item - 3) + list_row_offset;
        offset = static_cast<float>(offset * 80.0);
        double alpha = 255.0 - static_cast<float>(fabs(offset));
        if (alpha < 0.0)
            alpha = 0.0;
        unsigned int color =
            (static_cast<unsigned int>(static_cast<unsigned char>(alpha)) << 24) | 0xFFFFFF;
        scenario_name_tiles.set_color(color);

        std::vector<int> &ids = scenario_ids;
        scenario_name_tiles.render(
            scenario_list_anchor->position_x,
            scenario_list_anchor->position_y + offset,
            0, ids[scenario_index]);

        if ((get_score_data()->story_clear_difficulty_bits[ids[scenario_index]] &
                (1 << match_setup->difficulty)) != 0) {
            clear_badge.set_color(color);
            clear_badge.render(
                clear_badge_anchor->position_x, clear_badge_anchor->position_y + offset);
        }
    }

    double alpha = (1.0 - static_cast<float>(fabs(list_row_offset))) * 255.0;
    if (alpha < 0.0)
        alpha = 0.0;
    unsigned int color =
        (static_cast<unsigned int>(static_cast<unsigned char>(alpha)) << 24) | 0xFFFFFF;
    scenario_widgets[1]->set_color(color);
    scenario_widgets[2]->set_color(color);
    scenario_design.render();

    ::CDesignObjectBase *scenario = profile_info_anchor;
    profile_name_sprite->render(
        scenario->position_x + 88.0, scenario->position_y + 10.0);

    g_render_mode_manager.set_sampler_filter(D3DFilterPoint);
    guide.render();
    g_render_mode_manager.finish_frame();
    return true;
}

} // namespace th105
