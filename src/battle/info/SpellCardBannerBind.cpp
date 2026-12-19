#include "battle/info/SpellCardBanner.hpp"
#include "ui/scene/Title.hpp"

namespace th105 {
extern DesignTextureHandle g_common_spell_extra_handle;

void SpellCardBanner::bind(SpellDeck *deck, unsigned char side)
{
    SpellCardBanner &record = *this;
    record.spell_deck = deck;
    record.mirrored = side;

    unsigned width, height;
    g_title_resource_manager.get_texture_size(
        g_common_spell_extra_handle, &width, &height);
    record.frame_sprite.set_texture(
        g_common_spell_extra_handle, 0, 0, width, height);

    record.active = 0;
    record.alpha_primary = 0;
    record.alpha_secondary = 0;
    record.elapsed = 0;
}
}
