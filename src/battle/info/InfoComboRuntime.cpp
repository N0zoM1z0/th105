#include "InfoComboRuntime.hpp"
#include "battle/collision/Collision.hpp"

namespace th105 {

void ComboDisplay::render_combo(
    float x,
    float y,
    Character *fighter,
    std::deque<ComboLabel> *entries)
{
    damage = fighter->combo_damage;
    hits = fighter->combo_hits > 99 ? 99 : fighter->combo_hits;
    rate_percent = static_cast<float>(fighter->combo_rate * 100.0);
    limit = fighter->combo_limit;

    float item_y = 0.0f;
    for (int i = 0; i < ComboModifierSlotCount; ++i)
        labels[i]->enabled = 0;

    for (std::deque<ComboLabel>::iterator it = entries->begin();
         it != entries->end(); ++it) {
        labels[it->modifier_slot]->enabled = 1;
        labels[it->modifier_slot]->origin_x = it->offset_x;
        labels[it->modifier_slot]->origin_y = item_y;
        item_y += 12.0f;
    }

    design.render_offset(x, y);
}

} // namespace th105
