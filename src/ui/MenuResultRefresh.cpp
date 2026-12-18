#include "ResultMenu.hpp"

#include "../input/InputManager.hpp"

extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char *buffer, const char *format, ...);
extern "C" const char scenario_stand_path_format[];
extern "C" const char *__cdecl get_scenario_name(int scenario_id);
extern "C" th105::CInputManager *g_active_menu_input;

namespace th105 {

struct ResultTextureCall {
    TextureHandleResult load_texture(const char *, unsigned *, unsigned *);
};

void CMenuResult::refresh_selected_character()
{
    char path[260];

    g_title_resource_manager.release_texture(texture);
    if (selected_character != 15) {
        wsprintfA(
            path,
            scenario_stand_path_format,
            get_scenario_name(selected_character));
        texture = reinterpret_cast<ResultTextureCall *>(&g_title_resource_manager)
            ->load_texture(path, 0, 0).value;
        if (texture != 0) {
            character_sprite.set_texture(
                texture, 0, 0, 0x200, 0x1E0);
            character_sprite.set_color(0xFF808080);
        }
    }

    if (!initialized[selected_character]) {
        initialized[selected_character] = true;
        ResultList *list = &results[selected_character];
        list->set_character_id(selected_character);
        list->populate();
    }

    if (results[selected_character].item_count() != 0) {
        int count = results[selected_character].item_count();
        if (g_active_menu_input != 0)
            result_cursor.input_counter = &g_active_menu_input->hold.vertical;
        else
            result_cursor.input_counter = 0;
        result_cursor.selection = 0;
        result_cursor.window_start = 0;
        result_cursor.item_count = count;
        result_cursor.page_size = 16;
    }
}

} // namespace th105
