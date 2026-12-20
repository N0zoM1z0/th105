#include "SelectScenario.hpp"
#include "ui/design/DesignObjects.hpp"
#include "engine/RenderModeManager.hpp"
#include "config/ScoreData.hpp"

#include <math.h>

namespace th105 {

bool CSelectScenario::render()
{
    if (!g_render_mode_manager.begin_frame())
        return false;

    g_render_mode_manager.set_sampler_filter(D3DFilterLinear);
    g_render_mode_manager.prepare_frame();
    color_44.render(0.0f, 0.0f);
    color_21c.render(0.0f, 0.0f);
    design_2e4.render_through(501);

    for (int item = 0; item < 7; ++item) {
        unsigned int scenario_index =
            (scenario_count + item - 3 + player_cursor.selection) %
            scenario_count;
        float offset = static_cast<float>(item - 3) + transition;
        offset = static_cast<float>(offset * 80.0);
        double alpha = 255.0 - static_cast<float>(fabs(offset));
        if (alpha < 0.0)
            alpha = 0.0;
        unsigned int color =
            (static_cast<unsigned int>(static_cast<unsigned char>(alpha)) << 24) | 0xFFFFFF;
        color_174.set_color(color);

        std::vector<int> &ids = scenario_ids;
        color_174.render(
            static_cast<::CDesignObjectBase *>(selection_data)->position_x,
            static_cast<::CDesignObjectBase *>(selection_data)->position_y + offset,
            0, ids[scenario_index]);

        if ((get_score_data()->event_columns[ids[scenario_index]] &
                (1 << match_setup->difficulty)) != 0) {
            color_dc.set_color(color);
            color_dc.render(
                design_100->position_x, design_100->position_y + offset);
        }
    }

    double alpha = (1.0 - static_cast<float>(fabs(transition))) * 255.0;
    if (alpha < 0.0)
        alpha = 0.0;
    unsigned int color =
        (static_cast<unsigned int>(static_cast<unsigned char>(alpha)) << 24) | 0xFFFFFF;
    design_500[1]->set_color(color);
    design_500[2]->set_color(color);
    design_2e4.render();

    ::CDesignObjectBase *scenario = static_cast<::CDesignObjectBase *>(scenario_data);
    preview_data->render(
        scenario->position_x + 88.0, scenario->position_y + 10.0);

    g_render_mode_manager.set_sampler_filter(D3DFilterPoint);
    guide.render();
    g_render_mode_manager.finish_frame();
    return true;
}

} // namespace th105
