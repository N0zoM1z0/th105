#include "battle/scenario/ScenarioData.hpp"
// 0x00455850: fade update of a scenario render entry.
#include <list>
#include <stddef.h>
namespace th105 {
void CScenarioData::update_list(std::list<ScenarioRenderEntry> *entries)
{
    std::list<ScenarioRenderEntry>::iterator it = entries->begin();
    while (it != entries->end()) {
        if (it->delta > 0) {
            if (it->alpha < 255) {
                if (it->delta > 255 - it->alpha)
                    it->alpha = 255;
                else
                    it->alpha += it->delta;
            }
            if (it->resource_handle != 0)
                it->sprite.set_color((it->alpha << 24) | 0x00ffffffu);
            else
                it->sprite.set_color(it->alpha << 24);
            ++it;
        } else if (it->alpha < -it->delta) {
            it = entries->erase(it);
        } else {
            it->alpha += it->delta;
            if (it->resource_handle != 0)
                it->sprite.set_color((it->alpha << 24) | 0x00ffffffu);
            else
                it->sprite.set_color(it->alpha << 24);
            ++it;
        }
    }
}
}
