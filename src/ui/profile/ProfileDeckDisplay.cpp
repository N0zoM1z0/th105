// JP1.06a selected-card refresh, exact.
// Actual global nine-slot CSprite; no manually loaded vtable.
#include "ui/scene/Title.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/design/UiPrimitives.hpp"
#include "battle/spell/SpellData.hpp"
#include "battle/animation/EffectSprite.hpp"
#include "ProfileDeckEdit.hpp"
#include "ProfileUiFont.hpp"

namespace th105 {

// Shows a card's picture, text and category marks; a null card clears them.
void CProfileDeckEdit::show_record(SpellCardRecord *record)
{
    if (record == 0) {
        objects[17]->enabled = false;
        objects[5]->enabled = false;
        objects[6]->enabled = false;
        objects[12]->enabled = false;
        objects[13]->enabled = false;
        objects[14]->enabled = false;
        objects[15]->enabled = false;
        objects[16]->enabled = false;
        return;
    }

    g_title_resource_manager.release_title_resource_handle(description_texture);
    if (record->card_texture_handle != 0) {
        card_art_sprite.set_texture_options(
            record->card_texture_handle,
            0,
            0,
            g_spell_card_image_width,
            g_spell_card_image_height,
            -5,
            -5);
    }

    description_texture = g_title_resource_manager.create_text_texture(
        record->description.c_str(), &profile_editor_records, 220, 256, 0, 0);
    description_sprite.set_texture_options(
        description_texture, 0, 0, 220, 256, -70, -26);

    displayed_card_cost = static_cast<unsigned char>(record->kind_payload.value);
    if (record->kind == SPELL_RECORD_SKILL_CARD) {
        // The cost byte temporarily holds the skill group for its badge.
        objects[12]->enabled = displayed_card_cost == 0;
        objects[13]->enabled = displayed_card_cost == 1;
        objects[14]->enabled = displayed_card_cost == 2;
        objects[15]->enabled = displayed_card_cost == 3;
        objects[16]->enabled = displayed_card_cost == 4;
        objects[5]->enabled = false;
        objects[6]->enabled = false;
        displayed_card_cost = 1;
        objects[17]->enabled = false;
    } else {
        objects[17]->enabled = true;
        if (record->kind == SPELL_RECORD_SPELL_CARD) {
            objects[5]->enabled = false;
            objects[6]->enabled = true;
        } else {
            objects[5]->enabled = true;
            objects[6]->enabled = false;
        }
        objects[12]->enabled = false;
        objects[13]->enabled = false;
        objects[14]->enabled = false;
        objects[15]->enabled = false;
        objects[16]->enabled = false;
    }
}
}
