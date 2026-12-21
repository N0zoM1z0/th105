#include "InfoManagerResources.hpp"
#include "ui/design/DesignObjects.hpp"
#include "battle/collision/Collision.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include "engine/RenderModeManager.hpp"
#include "../../ui/design/UiPrimitives.hpp"

#include <deque>

namespace th105 {

static __forceinline void set_sprite_scale(
    CSprite *sprite,
    float scale)
{
    sprite->scale_x = scale;
    sprite->scale_y = scale;
}

void PlayerInfoPanel::render_hand(float shift)
{
    if (fighter->hide_card_hand != 0)
        return;

    g_render_mode_manager.set_blend_mode(RenderBlendAlpha);
    int index = fighter->hand_count - 1;
    if (index < 0)
        return;

    do {
        float x;
        if (index > 0) {
            if (side == 0)
                x = card_charge_gauges[index]->position_x;
            else
                x = card_charge_gauges[index]->position_x - card_scale * first_card_width;

            set_sprite_scale(
                &fighter->hand[index].card_sprite,
                card_scale);
        } else {
            if (side == 0)
                x = card_charge_gauges[index]->position_x;
            else
                x = card_charge_gauges[index]->position_x - first_card_width;

            set_sprite_scale(
                &fighter->hand[index].card_sprite,
                1.0f);
        }

        fighter->hand[static_cast<unsigned>(index)].card_sprite.render(
            x, card_charge_gauges[index]->position_y + shift);

        --index;
    } while (index >= 0);
}

} // namespace th105
