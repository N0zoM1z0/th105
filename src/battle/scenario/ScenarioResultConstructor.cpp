#include "ScenarioData.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/scene/Title.hpp"

namespace th105 {

ScenarioResultResource::ScenarioResultResource()
    : texture(0)
{
    CDesignBase *design = &design_008;
    design->load("data/infoeffect/result/result.dat");
    design->bind_object_alt(&primary_03c[0], 6);
    design->bind_object_alt(&primary_03c[1], 3);
    design->bind_object_alt(&primary_03c[2], 4);
    design->bind_object_alt(&primary_03c[3], 5);
    primary_03c[0]->enabled = true;
    primary_03c[1]->enabled = true;
    primary_03c[2]->enabled = true;
    primary_03c[3]->enabled = true;

    unsigned int loaded;
    texture = *g_title_resource_manager.load_texture(
        &loaded, "data/infoeffect/result/rankFont.bmp", 0, 0);
    tile_05c.set_texture_options(texture, 0, 0, 64, 64, 32, 32);

    for (int i = 0; i < 3; ++i) {
        design->find_object(reinterpret_cast<::CDesignObjectBase **>(&secondary_04c[i]), (i + 1) * 10);
        values[i] = 3;
    }
    active = 0;
}

} // namespace th105
