#include "input/InputButtonIndex.hpp"
#include "characters/FighterCommandBits.hpp"
#include "engine/SceneIds.hpp"
#include "SelectScenario.hpp"
#include "ui/design/DesignObjects.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/MenuInputRuntime.hpp"
#include "UiMenuStackControl.hpp"
#include "MenuSelect.hpp"
#include "audio/BgmTransition.hpp"

#include "input/InputSelection.hpp"
#include "input/DirectInputScanCodes.hpp"

extern "C" void __cdecl play_bgm(const char *path);
extern "C" const char title_bgm_path[];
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
    if (has_menu_above_suspended())
        return g_scene_mode == SceneTitle ? SceneTitle : SceneSelectScenario;

    if (scenario_input != 0 && scenario_input->hold.buttons[InputButtonC] == 1) {
        dispatch_indexed_event(SystemSoundConfirm);
        install_menu_object(new CMenuSelect);
        return SceneSelectScenario;
    }

    if (is_menu_initial_press(ScanEscape, 0, 0, 0))
        return SceneTitle;
    return update_selection();
}

void CSelectScenario::on_scene_enter(int previous_scene)
{
    match_setup = get_match_setup();
    if (previous_scene != SceneTitle)
        play_bgm(title_bgm_path);

    CInputManager *player_input =
        get_selected_input(0);
    scenario_input = player_input;
    bind_scenario_cursor_vertical(
        scenario_cursor, player_input, scenario_count, 0);
    bind_scenario_cursor_horizontal(
        difficulty_cursor, scenario_input, 4, 0);

    int index = 0;
    while (index < scenario_count) {
        if (match_setup->sides[0].character_key ==
            scenario_ids[index]) {
            scenario_cursor.selection = index;
            break;
        }
        ++index;
    }

    match_setup->difficulty = get_game_config()->difficulty;
    difficulty_indicators[match_setup->difficulty]->enabled = true;
    difficulty_cursor.selection = match_setup->difficulty;
    apply_scenario(match_setup->sides[0].character_key);
}

int CSelectScenario::update_selection()
{
    int one = 1;
    guide.update();

    if (list_scroll_ticks != 0) {
        --list_scroll_ticks;
        list_row_offset = static_cast<float>(
            (1.0 - lookup_orientation_cosine(list_scroll_ticks * 18)) *
            0.5 * list_scroll_start_offset);
    }

    if (difficulty_cursor.update()) {
        dispatch_indexed_event(SystemSoundCursor);
        match_setup->difficulty = difficulty_cursor.selection;
        difficulty_indicators[0]->enabled = match_setup->difficulty == DifficultyEasy;
        difficulty_indicators[1]->enabled = match_setup->difficulty == one;
        difficulty_indicators[2]->enabled = match_setup->difficulty == DifficultyHard;
        difficulty_indicators[3]->enabled = match_setup->difficulty == DifficultyLunatic;
    }

    if (scenario_cursor.update()) {
        dispatch_indexed_event(SystemSoundCursor);
        unsigned int index = scenario_cursor.selection;
        match_setup->sides[0].character_key =
            scenario_ids[index];
        apply_scenario(match_setup->sides[0].character_key);
        if (scenario_input->hold.vertical > 0) {
            list_scroll_ticks = 10;
            list_row_offset = static_cast<float>(list_row_offset + 1.0);
            list_scroll_start_offset = list_row_offset;
        } else {
            list_scroll_ticks = 10;
            list_row_offset = static_cast<float>(list_row_offset - 1.0);
            list_scroll_start_offset = list_row_offset;
        }
    } else if (scenario_input->hold.buttons[InputButtonA] == one) {
        dispatch_indexed_event(SystemSoundConfirm);
        prepare_scenario_match(0);
        fade_bgm(1000, 0);
        return SceneLoading;
    } else if (scenario_input->hold.buttons[InputButtonB] == one) {
        dispatch_indexed_event(SystemSoundCancel);
        return SceneTitle;
    }
    return SceneSelectScenario;
}

} // namespace th105
