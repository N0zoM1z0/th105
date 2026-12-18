#include "battle/scenario/ScenarioData.hpp"
// JP1.06a 0x00455850: scenario render-entry fade update.
// Uses the shared scenario and list-entry owners. See docs/SCENARIO_LIST_FADE_2026_10_29.md.
#include <list>
#include <stddef.h>
namespace th105 {
void CScenarioData::update_list(std::list<ScenarioRenderEntry9C> *entries)
{
    std::list<ScenarioRenderEntry9C>::iterator it=entries->begin();
    while(it!=entries->end()) {
        if(it->delta>0) {
            if(it->alpha<255) {
                if(it->delta>255-it->alpha) it->alpha=255;
                else it->alpha+=it->delta;
            }
            if(it->resource_handle!=0)
                it->sprite_004.set_color((static_cast<unsigned>(it->alpha)<<24)|0x00ffffffu);
            else
                it->sprite_004.set_color(static_cast<unsigned>(it->alpha)<<24);
            ++it;
        } else if(it->alpha < -it->delta) {
            it=entries->erase(it);
        } else {
            it->alpha+=it->delta;
            if(it->resource_handle!=0)
                it->sprite_004.set_color((static_cast<unsigned>(it->alpha)<<24)|0x00ffffffu);
            else
                it->sprite_004.set_color(static_cast<unsigned>(it->alpha)<<24);
            ++it;
        }
    }
}
}
