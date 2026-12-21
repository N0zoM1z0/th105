#include "MenuPractice.hpp"
#include "battle/WeatherIds.hpp"

#include "input/InputManager.hpp"

extern "C" th105::CInputManager *g_active_menu_input;

namespace th105 {

static inline void bind_practice_horizontal_cursor(
    MenuCursorState *cursor, CInputManager *input, int count)
{
    if (input)
        cursor->input_counter = &input->hold.horizontal;
    else
        cursor->input_counter = 0;
    cursor->selection = 0;
    cursor->window_start = 0;
    cursor->item_count = count;
    cursor->page_size = 0;
}

void CMenuPractice::configure_subcursor(int row)
{
    MenuCursorState &cursor = cursors[OptionCursor];
    switch (row) {
    default:
        if (option_items[row].size()) {
            bind_practice_horizontal_cursor(
                &cursor,
                g_active_menu_input,
                static_cast<int>(option_items[row].size()));
            cursor.selection = settings->menu_options[row - WeatherRow];
        } else {
            bind_practice_horizontal_cursor(&cursor, g_active_menu_input, 1);
        }
        break;
    case WeatherRow:
        bind_practice_horizontal_cursor(&cursor, g_active_menu_input, FIXED_WEATHER_COUNT + 1);
        cursor.selection = settings->weather_choice;
        break;
    }
}

CMenuPractice::~CMenuPractice()
{
    g_title_resource_manager.release_title_resource_handle(texture);
    design.virtual_cleanup();
}

} // namespace th105
