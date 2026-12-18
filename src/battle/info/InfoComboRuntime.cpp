#include "InfoComboRuntime.hpp"
#include "battle/collision/Collision.hpp"

namespace th105 {

void InfoComboResourceRuntimeView::render_combo(
    float x,
    float y,
    Character *fighter,
    std::deque<InfoComboEntry> *entries)
{
    value_60 = fighter->combo_damage;
    value_5c = fighter->combo_hits > 99 ? 99 : fighter->combo_hits;
    value_64 = static_cast<float>(fighter->combo_rate * 100.0);
    value_68 = fighter->combo_limit;

    float item_y = 0.0f;
    for (int i = 0; i < 6; ++i)
        items[i]->enabled_14 = 0;

    for (std::deque<InfoComboEntry>::iterator it = entries->begin();
         it != entries->end(); ++it) {
        items[it->item_index]->enabled_14 = 1;
        items[it->item_index]->base_x_04 = it->value_00;
        items[it->item_index]->base_y_08 = item_y;
        item_y += 12.0f;
    }

    design.render_offset(x, y);
}

} // namespace th105
