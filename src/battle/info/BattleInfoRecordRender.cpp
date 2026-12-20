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
    if (fighter->unknown_4e7 != 0)
        return;

    g_render_mode_manager.set_blend_mode(RenderBlendAlpha);
    int index = fighter->hand_count - 1;
    if (index < 0)
        return;

    do {
        float x;
        if (index > 0) {
            if (side == 0)
                x = card_fill[index]->position_x;
            else
                x = card_fill[index]->position_x - card_scale * first_card_width;

            set_sprite_scale(
                &fighter->hand[index].sprite_04,
                card_scale);
        } else {
            if (side == 0)
                x = card_fill[index]->position_x;
            else
                x = card_fill[index]->position_x - first_card_width;

            set_sprite_scale(
                &fighter->hand[index].sprite_04,
                1.0f);
        }

        typedef std::deque<FighterSequenceSlot> NativeSequenceDeque;
        NativeSequenceDeque *sequence = reinterpret_cast<NativeSequenceDeque *>(
            &fighter->hand);
        (*sequence)[static_cast<unsigned>(index)].sprite_04.render(
            x, card_fill[index]->position_y + shift);

        --index;
    } while (index >= 0);
}

} // namespace th105
