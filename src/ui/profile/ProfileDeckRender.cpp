#include "ui/profile/ProfileDeckEdit.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/design/UiPrimitives.hpp"
#include "ui/profile/ProfileUiInfrastructure.hpp"
#include "ui/profile/ProfileMenu.hpp"

namespace th105 {

void CProfileDeckEdit::render()
{
    CSprite sprite;
    objects[0]->origin_y = static_cast<float>(
        (card_list_cursor.selection - card_list_cursor.window_start) * 16.0);
    objects[18]->enabled = draft_card_count != REQUIRED_DECK_CARDS;
    objects[19]->enabled = !objects[18]->enabled;
    character_stand->render(-64.0f, 0.0f);
    render_cursor(static_cast<float>(objects[0]->position_x + 8.0),
                  static_cast<float>(objects[0]->origin_y + objects[0]->position_y),
                  384.0f);
    float grid_x = static_cast<float>(objects[2]->position_x + 304.0 - 128.0);
    float grid_y = static_cast<float>(objects[2]->position_y + 64.0 + 2.0);
    ProfileDeckCountMap::iterator count;
    count = draft_counts.begin();
    int pending = 0;
    int drawn = 0;
    while ((count != draft_counts.end() || pending > 0) && drawn < 40) {
        if (pending == 0) {
            pending = count->second;
            if (pending != 0) {
                sprite.set_texture(
                    resources.find_local_then_common_spell_record(count->first)->card_texture_handle,
                    0, 0, g_spell_card_image_width, g_spell_card_image_height);
                sprite.scale_x = 0.5f;
                sprite.scale_y = 0.5f;
            }
            ++count;
            if (pending == 0)
                continue;
        }
        float x = static_cast<float>(static_cast<float>(drawn % 10) *
            static_cast<float>((g_spell_card_image_width >> 1) + 4) + grid_x);
        float y = static_cast<float>(static_cast<float>((g_spell_card_image_height >> 1) + 6) *
            (drawn / 10) + grid_y + 128.0 + 2.0);
        if (drawn >= 33) {
            unsigned color = (static_cast<unsigned>(39 - drawn) * 0x28000000u) | 0x00FFFFFFu;
            CSpriteBase &base = sprite;
            base.vertices[0].color = base.vertices[1].color =
                base.vertices[2].color = base.vertices[3].color = color;
        }
        sprite.render(x, y);
        ++drawn;
        --pending;
    }
    design.render();
    if (common_tree == 0)
        _invalid_parameter_noinfo();
    for (int row = 0; row < CARD_LIST_PAGE_ROWS && row + card_list_cursor.window_start < static_cast<int>(filtered_cards.size()); ++row) {
        float x = static_cast<float>(objects[0]->position_x + 16.0);
        float y = static_cast<float>(16.0f * row + objects[0]->position_y);
        int available = available_count_for_index(card_list_cursor.window_start + row);
        if (available != 0) {
            int width = static_cast<int>(filtered_cards[card_list_cursor.window_start + row]->second.name.size()) * 8 < 200
                ? static_cast<int>(filtered_cards[card_list_cursor.window_start + row]->second.name.size()) * 8 : 200;
            sprite.set_texture(
                filtered_cards[card_list_cursor.window_start + row]->second.name_atlas_texture,
                0, filtered_cards[card_list_cursor.window_start + row]->second.name_atlas_y, width, SPELL_NAME_ROW_HEIGHT);
        } else {
            sprite.set_texture(digit_atlas_texture, 0, 160, 160, 16);
        }
        sprite.render(x, y);
        // The native clear is at ESP+0x20 while an index argument is pushed.
        int copies_in_draft = 0;
        count = draft_counts.find(
            static_cast<short>(static_cast<unsigned short>(filtered_cards[card_list_cursor.window_start + row]->first)));
        if (count != draft_counts.end())
            copies_in_draft = count->second;
        const int highlight = card_list_cursor.window_start + row == card_list_cursor.selection && editing_card_count != 0;
        card_count_digits.render(
            static_cast<float>(objects[1]->position_x + 40.0 + 21.0), y,
            highlight,
            available % 10);
        card_count_digits.render(
            static_cast<float>(objects[1]->position_x + 40.0 + 7.0), y,
            (card_list_cursor.window_start + row == card_list_cursor.selection && editing_card_count != 0) + 2,
            available / 10);
        card_count_digits.render(
            static_cast<float>(objects[1]->position_x + 40.0), y,
            card_list_cursor.window_start + row == card_list_cursor.selection && editing_card_count != 0,
            copies_in_draft);
    }
    if (available_count_for_index(card_list_cursor.selection) != 0) {
        int width = static_cast<int>(filtered_cards[card_list_cursor.selection]->second.name.size()) * 8 < 272
            ? static_cast<int>(filtered_cards[card_list_cursor.selection]->second.name.size()) * 8 : 272;
        sprite.set_texture(
            filtered_cards[card_list_cursor.selection]->second.name_atlas_texture,
            0, filtered_cards[card_list_cursor.selection]->second.name_atlas_y, width, SPELL_NAME_ROW_HEIGHT);
        sprite.render(static_cast<float>(grid_x + 56.0), static_cast<float>(grid_y + 4.0));
        if (filtered_cards[card_list_cursor.selection]->second.card_texture_handle != 0)
            card_art_sprite.render(grid_x, grid_y);
        description_sprite.render(grid_x, grid_y);
    }
    character_name_sprite.render(0.0f, 0.0f);
    render_profile_player_slot(edited_profile, 0.0f, 0.0f);
    render_profile_menu_footer();
    for (int index = 0; index < 4; ++index)
        guides[index].render();
}
} // namespace th105
