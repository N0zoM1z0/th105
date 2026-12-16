#include "ScenarioData.hpp"
#include "ui/Title.hpp"

namespace th105 {

ScenarioResultResource::ScenarioResultResource()
    : texture_058(0)
{
    CDesignBase *design = &design_008;
    design->load("data/infoeffect/result/result.dat");
    design->bind_object_alt(reinterpret_cast<UiDesignObject **>(&primary_03c[0]), 6);
    design->bind_object_alt(reinterpret_cast<UiDesignObject **>(&primary_03c[1]), 3);
    design->bind_object_alt(reinterpret_cast<UiDesignObject **>(&primary_03c[2]), 4);
    design->bind_object_alt(reinterpret_cast<UiDesignObject **>(&primary_03c[3]), 5);
    primary_03c[0]->enabled_14 = true;
    primary_03c[1]->enabled_14 = true;
    primary_03c[2]->enabled_14 = true;
    primary_03c[3]->enabled_14 = true;

    unsigned int loaded;
    texture_058 = *g_title_resource_manager.load_texture(
        &loaded, "data/infoeffect/result/rankFont.bmp", 0, 0);
    tile_05c.set_texture_options(texture_058, 0, 0, 64, 64, 32, 32);

    for (int i = 0; i < 3; ++i) {
        design->find_object(reinterpret_cast<UiDesignObject **>(&secondary_04c[i]), (i + 1) * 10);
        values_100[i] = 3;
    }
    state_000 = 0;
}

} // namespace th105
