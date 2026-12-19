#include "ui/profile/ProfileDeckEdit.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/design/UiPrimitives.hpp"
#include "ui/profile/ProfileUiInfrastructure.hpp"
#include "ui/profile/ProfileMenu.hpp"
#include <map>
#include <deque>

namespace th105 {
extern unsigned g_spell_texture_upload_state;
extern unsigned g_spell_texture_load_state;
typedef std::map<int, SpellRecordView> DeckRenderSpellMap;
typedef std::deque<DeckRenderSpellMap::iterator> DeckRenderIteratorDeque;
struct DeckFooterView { void render_profile_menu_footer(); };
template<class T> static T &deck_render_field(void *object, unsigned offset)
{
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(object) + offset);
}
#define DECK_INDEX(index) reinterpret_cast<DeckRenderIteratorDeque &>(filtered)[index]

void CProfileDeckEdit::render()
{
    CSprite sprite;
    deck_render_field<float>(objects[0], 8) = static_cast<float>(
        (cursor_3e4.selection - cursor_3e4.window_start) * 16.0);
    objects[18]->enabled = total != 20;
    objects[19]->enabled = !objects[18]->enabled;
    stand_0c->render(-64.0f, 0.0f);
    render_cursor(static_cast<float>(objects[0]->position_x + 8.0),
                  static_cast<float>(deck_render_field<float>(objects[0], 8) + objects[0]->position_y),
                  384.0f);
    float grid_x = static_cast<float>(objects[2]->position_x + 304.0 - 128.0);
    float grid_y = static_cast<float>(objects[2]->position_y + 64.0 + 2.0);
    ProfileDeckCountMap::iterator count;
    count = counts.begin();
    int pending = 0;
    int drawn = 0;
    while ((count != counts.end() || pending > 0) && drawn < 40) {
        if (pending == 0) {
            pending = count->second;
            if (pending != 0) {
                sprite.set_texture(
                    resources.find_local_then_common_spell_record(count->first)->card_texture_handle,
                    0, 0, g_spell_texture_load_state, g_spell_texture_upload_state);
                sprite.scale_x = 0.5f;
                sprite.scale_y = 0.5f;
            }
            ++count;
            if (pending == 0)
                continue;
        }
        float x = static_cast<float>(static_cast<float>(drawn % 10) *
            static_cast<float>((g_spell_texture_load_state >> 1) + 4) + grid_x);
        float y = static_cast<float>(static_cast<float>((g_spell_texture_upload_state >> 1) + 6) *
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
    for (int row = 0; row < 15 && row + cursor_3e4.window_start < static_cast<int>(filtered.size()); ++row) {
        float x = static_cast<float>(objects[0]->position_x + 16.0);
        float y = static_cast<float>(16.0f * row + objects[0]->position_y);
        int available = available_count_for_index(cursor_3e4.window_start + row);
        if (available != 0) {
            int width = static_cast<int>(DECK_INDEX(cursor_3e4.window_start + row)->second.name_00.size()) * 8 < 200
                ? static_cast<int>(DECK_INDEX(cursor_3e4.window_start + row)->second.name_00.size()) * 8 : 200;
            sprite.set_texture(
                DECK_INDEX(cursor_3e4.window_start + row)->second.batch_texture_handle,
                0, DECK_INDEX(cursor_3e4.window_start + row)->second.value_48, width, 16);
        } else {
            sprite.set_texture(texture_258, 0, 160, 160, 16);
        }
        sprite.render(x, y);
        // The native clear is at ESP+0x20 while an index argument is pushed.
        int owned = 0;
        count = counts.find(
            static_cast<short>(static_cast<unsigned short>(DECK_INDEX(cursor_3e4.window_start + row)->first)));
        if (count != counts.end())
            owned = count->second;
        const int highlight = cursor_3e4.window_start + row == cursor_3e4.selection && flags_40c[3] != 0;
        tile.render(
            static_cast<float>(objects[1]->position_x + 40.0 + 21.0), y,
            highlight,
            available % 10);
        tile.render(
            static_cast<float>(objects[1]->position_x + 40.0 + 7.0), y,
            (cursor_3e4.window_start + row == cursor_3e4.selection && flags_40c[3] != 0) + 2,
            available / 10);
        tile.render(
            static_cast<float>(objects[1]->position_x + 40.0), y,
            cursor_3e4.window_start + row == cursor_3e4.selection && flags_40c[3] != 0,
            owned);
    }
    if (available_count_for_index(cursor_3e4.selection) != 0) {
        int width = static_cast<int>(DECK_INDEX(cursor_3e4.selection)->second.name_00.size()) * 8 < 272
            ? static_cast<int>(DECK_INDEX(cursor_3e4.selection)->second.name_00.size()) * 8 : 272;
        sprite.set_texture(
            DECK_INDEX(cursor_3e4.selection)->second.batch_texture_handle,
            0, DECK_INDEX(cursor_3e4.selection)->second.value_48, width, 16);
        sprite.render(static_cast<float>(grid_x + 56.0), static_cast<float>(grid_y + 4.0));
        if (DECK_INDEX(cursor_3e4.selection)->second.card_texture_handle != 0)
            sprite_1c4.render(grid_x, grid_y);
        sprite_98.render(grid_x, grid_y);
    }
    sprite_304.render(0.0f, 0.0f);
    render_profile_player_slot(player_04, 0.0f, 0.0f);
    reinterpret_cast<DeckFooterView *>(this)->render_profile_menu_footer();
    for (int index = 0; index < 4; ++index)
        guides[index].render();
}
#undef DECK_INDEX
} // namespace th105
