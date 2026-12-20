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
extern unsigned g_spell_texture_load_state;
extern unsigned g_spell_texture_upload_state;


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
            g_spell_texture_load_state,
            g_spell_texture_upload_state,
            -5,
            -5);
    }

    description_texture = g_title_resource_manager.create_text_texture(
        record->description.c_str(), &profile_editor_records, 220, 256, 0, 0);
    description_sprite.set_texture_options(
        description_texture, 0, 0, 220, 256, -70, -26);

    color = static_cast<unsigned char>(record->value_1e.value);
    if (record->kind == SPELL_RECORD_SKILL_CARD) {
        objects[12]->enabled = color == 0;
        objects[13]->enabled = color == 1;
        objects[14]->enabled = color == 2;
        objects[15]->enabled = color == 3;
        objects[16]->enabled = color == 4;
        objects[5]->enabled = false;
        objects[6]->enabled = false;
        color = 1;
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
