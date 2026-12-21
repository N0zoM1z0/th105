#include "engine/Sprite.hpp"
#include "battle/CardRewards.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ProfileMenu.hpp"
#include "ui/design/UiPrimitives.hpp"
#include "ProfileUiInfrastructure.hpp"
#include "ui/replay/FileList.hpp"
#include "ui/design/DesignBaseLifetime.hpp"
#include "ui/select/UiSelectionState.hpp"

namespace th105 {

void Menu::hide_profile_message()
{
    g_profile_message_main->enabled = false;
    g_profile_message_choice_b->enabled = false;
    g_profile_message_choice_c->enabled = false;
    g_profile_message_choice_a->enabled = false;
    g_profile_message_choice_d->enabled = false;
}

void Menu::initialize_profile_menu()
{
    g_profile_ui_files.CProfileList::populate();
    int item_count = g_profile_ui_files.item_count();
    if (g_active_menu_input)
        g_profile_global_cursor.input_counter =
            &g_active_menu_input->hold.vertical;
    else
        g_profile_global_cursor.input_counter = 0;
    g_profile_global_cursor.selection = 0;
    g_profile_global_cursor.window_start = 0;
    g_profile_global_cursor.item_count = item_count;
    g_profile_global_cursor.page_size = 16;
}

void Menu::render_profile_menu_footer()
{
    if (g_profile_message_main->enabled) {
        g_profile_footer_background.CDesignBase::render();
        g_profile_message_sprite.render(
            static_cast<float>(g_profile_message_main->position_x + 4.0),
            static_cast<float>(g_profile_message_main->position_y + 10.0));
    }
}

extern "C" void __stdcall render_menu_list(bool alternate)
{
    g_profile_character_background.render(352.0f, 88.0f);
    if (alternate) {
        g_menu_cursor_sprite.scale_x = 0.5f;
        g_menu_cursor_sprite.scale_y = 1.0f;
        float y = static_cast<float>(
            static_cast<double>(
                g_profile_global_cursor.selection -
                g_profile_global_cursor.window_start) *
                16.0 +
            128.0);
        g_menu_cursor_sprite.render(388.0f, y);
    }

    unsigned int i = 0;
    do {
        float row = static_cast<float>(i);
        float y = static_cast<float>(
            static_cast<double>(row) * 16.0 + 128.0);
        g_profile_ui_files.render_item(
            392.0f,
            y,
            i + g_profile_global_cursor.window_start);
        ++i;
    } while (i < 16);
}

void Menu::render_profile_player_slot(
    PlayerSlotRecord *player, float x, float y)
{
    g_profile_player_list.CDesignBase::render_offset(x, y);
    ::CDesignObjectBase *anchor = g_profile_player_anchor;
    player->name_sprite.render(
            static_cast<float>(anchor->position_x + 88.0 + x),
            static_cast<float>(anchor->position_y + 10.0 + y));
}


void Menu::render_profile_tiles()
{
    int i = 0;
    signed char count = static_cast<signed char>(g_card_reward_rolls);
    if (count <= 0)
        return;
    do {
        if (i >= 32)
            break;
        float y = static_cast<float>(
            static_cast<double>(i % 16) * 16.0 + 125.0);
        float x = static_cast<float>(
            static_cast<double>(i / 16) * 260.0 + 60.0);
        g_profile_tile.render(x, y, 0, i);
        ++i;
        count = static_cast<signed char>(g_card_reward_rolls);
    } while (i < count);
}

} // namespace th105
