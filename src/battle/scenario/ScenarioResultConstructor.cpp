#include "ScenarioData.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/scene/Title.hpp"

namespace th105 {

ScenarioResultResource::ScenarioResultResource() : rank_font_texture(0)
{
    CDesignBase *design = &result_design;
    design->load("data/infoeffect/result/result.dat");
    design->bind_object_alt(&panels[0], 6);
    design->bind_object_alt(&panels[1], 3);
    design->bind_object_alt(&panels[2], 4);
    design->bind_object_alt(&panels[3], 5);
    panels[0]->enabled = true;
    panels[1]->enabled = true;
    panels[2]->enabled = true;
    panels[3]->enabled = true;

    rank_font_texture =
        g_title_resource_manager.load_texture("data/infoeffect/result/rankFont.bmp", 0, 0);
    rank_icon.set_texture_options(rank_font_texture, 0, 0, 64, 64, 32, 32);

    for (int i = 0; i < RankCount; ++i) {
        design->find_object(&rank_anchors[i], (i + 1) * 10);
        rank_levels[i] = InitialRankLevel;
    }
    active = 0;
}

} // namespace th105
