#include "characters/CharacterIds.hpp"
#include "engine/SceneIds.hpp"
#include "ResultMenu.hpp"
#include "ui/design/DesignObjects.hpp"

#include "config/ScoreData.hpp"
#include "input/InputManager.hpp"

#include <cstring>
#include <vector>

template __declspec(noinline) void std::vector<long>::push_back(const long &);

extern "C" const char menu_result_design_path[] = "data/menu/result/result.dat";
extern "C" th105::CInputManager *g_active_menu_input;

namespace th105 {

CMenuResult::CMenuResult()
    : texture(0)
{
    g_scene_mode = SceneNoRequest;
    design.load(menu_result_design_path);
    design.bind_object_alt(&selection, 100);
    selection->enabled = true;

    available_characters.clear();
    int character = 0;
    do {
        if (get_score_data()->story_route_available[character] != 0)
            available_characters.push_back(static_cast<long>(character));
        ++character;
    } while (character < CharacterCount);

    character_count = available_characters.size();
    selected_character = available_characters[0];

    int count = character_count;
    if (g_active_menu_input != 0)
        character_cursor.input_counter = &g_active_menu_input->hold.horizontal;
    else
        character_cursor.input_counter = 0;
    character_cursor.item_count = count;
    character_cursor.selection = 0;
    character_cursor.window_start = 0;
    character_cursor.page_size = 0;

    std::memset(initialized, 0, sizeof(initialized));
    guide.load(11);
    guide.visible = true;
    refresh_selected_character();
}

CMenuResult::~CMenuResult()
{
    g_title_resource_manager.release_title_resource_handle(texture);

    ResultList *list = results;
    int count = 15;
    do {
        list->shutdown();
        ++list;
        --count;
    } while (count != 0);

    design.virtual_cleanup();
}

bool CMenuResult::update()
{
    if (results[selected_character].item_count() == 0)
        return false;
    return update_active();
}

void CMenuResult::render()
{
    if (texture != 0)
        character_sprite.render(-64.0f, 0.0f);

    const float x = selection->position_x + 128.0f;
    const float y = selection->position_y;
    render_cursor(
        x,
        y + static_cast<float>(
                result_cursor.selection - result_cursor.window_start) *
                16.0f,
        512.0f);

    unsigned int row = 0;
    do {
        unsigned int index = result_cursor.window_start + row;
        results[selected_character].render_item(
            x,
            y + static_cast<float>(row) * 16.0f,
            index);
        ++row;
    } while (row < 16);

    design.render();
    guide.render();
}

} // namespace th105
