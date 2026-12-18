#include "SelectScenario.hpp"
#include "UiSelectionState.hpp"
#include "MenuSelect.hpp"
#include "audio/BgmTransition.hpp"

#include "../input/InputSelection.hpp"

extern "C" void __cdecl play_bgm(const char *path);
extern "C" const char title_bgm_path[];
extern "C" void __cdecl dispatch_indexed_event(unsigned index);
extern "C" bool __cdecl is_menu_initial_press(
    int primary, int modifier_a, int modifier_b, int modifier_c);
void __cdecl install_menu_object(void *object);
extern "C" void __cdecl _invalid_parameter_noinfo();
extern "C" int g_scene_mode;

namespace th105 {

float __cdecl lookup_orientation_cosine(int angle);
void __cdecl prepare_scenario_match(int player);

namespace {

inline void bind_scenario_cursor_vertical(
    MenuCursorState &cursor, CInputManager *input, int count, int page)
{
    if (input)
        cursor.input_counter = &input->hold.vertical;
    else
        cursor.input_counter = 0;
    cursor.selection = 0;
    cursor.window_start = 0;
    cursor.item_count = count;
    cursor.page_size = page;
}

inline void bind_scenario_cursor_horizontal(
    MenuCursorState &cursor, CInputManager *input, int count, int page)
{
    if (input)
        cursor.input_counter = &input->hold.horizontal;
    else
        cursor.input_counter = 0;
    cursor.selection = 0;
    cursor.window_start = 0;
    cursor.item_count = count;
    cursor.page_size = page;
}

} // namespace

extern MatchSetup *get_match_setup();

int CSelectScenario::update()
{
    if (has_ui_selection_state_changed())
        return g_scene_mode == 2 ? 2 : 16;

    if (input_0c != 0 && input_0c->hold.buttons[2] == 1) {
        dispatch_indexed_event(0x28);
        install_menu_object(new CMenuSelect);
        return 16;
    }

    if (is_menu_initial_press(1, 0, 0, 0))
        return 2;
    return update_selection();
}

void CSelectScenario::on_scene_enter(int previous_scene)
{
    match_setup = get_match_setup();
    if (previous_scene != 2)
        play_bgm(title_bgm_path);

    CInputManager *player_input =
        reinterpret_cast<CInputManager *>(get_selected_input(0));
    input_0c = player_input;
    bind_scenario_cursor_vertical(
        player_cursor, player_input, scenario_count, 0);
    bind_scenario_cursor_horizontal(
        scenario_cursor, input_0c, 4, 0);

    int index = 0;
    while (index < scenario_count) {
        if (match_setup->sides[0].character_key_00 ==
            scenario_ids[index]) {
            player_cursor.selection = index;
            break;
        }
        ++index;
    }

    match_setup->difficulty = get_game_config()->difficulty;
    design_600[match_setup->difficulty]->enabled = true;
    scenario_cursor.selection = match_setup->difficulty;
    apply_scenario(match_setup->sides[0].character_key_00);
}

int CSelectScenario::update_selection()
{
    int one = 1;
    guide.update();

    if (timer_338 != 0) {
        --timer_338;
        transition = static_cast<float>(
            (1.0 - lookup_orientation_cosine(timer_338 * 18)) *
            0.5 * preview_alpha);
    }

    if (scenario_cursor.update()) {
        dispatch_indexed_event(0x27);
        match_setup->difficulty = scenario_cursor.selection;
        design_600[0]->enabled = match_setup->difficulty == 0;
        design_600[1]->enabled = match_setup->difficulty == one;
        design_600[2]->enabled = match_setup->difficulty == 2;
        design_600[3]->enabled = match_setup->difficulty == 3;
    }

    if (player_cursor.update()) {
        dispatch_indexed_event(0x27);
        unsigned int index = player_cursor.selection;
        match_setup->sides[0].character_key_00 =
            scenario_ids[index];
        apply_scenario(match_setup->sides[0].character_key_00);
        if (input_0c->hold.vertical > 0) {
            timer_338 = 10;
            transition = static_cast<float>(transition + 1.0);
            preview_alpha = transition;
        } else {
            timer_338 = 10;
            transition = static_cast<float>(transition - 1.0);
            preview_alpha = transition;
        }
    } else if (input_0c->hold.buttons[0] == one) {
        dispatch_indexed_event(0x28);
        prepare_scenario_match(0);
        fade_bgm(1000, 0);
        return 6;
    } else if (input_0c->hold.buttons[1] == one) {
        dispatch_indexed_event(0x29);
        return 2;
    }
    return 16;
}

} // namespace th105
