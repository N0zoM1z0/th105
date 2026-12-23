#include "input/InputButtonIndex.hpp"
#include "engine/SceneIds.hpp"
#include "ui/select/SelectConstructor.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/select/MenuSelect.hpp"
#include "ui/select/UiMenuStackControl.hpp"
#include "input/MenuInput.hpp"
#include "battle/GameMode.hpp"
#include "input/DirectInputScanCodes.hpp"
#include "input/InputSelection.hpp"
#include "input/InputSelectionInitialization.hpp"
#include "ui/menu/MenuSceneData.hpp"

namespace th105 {

int CSelect::update()
{
    if (has_menu_above_suspended())
        return g_scene_mode == SceneTitle ? SceneTitle : SceneSelect;
    for (int i = 0; i < 2; ++i) {
        if (inputs[i] && inputs[i]->hold.buttons[InputButtonC] == 1) {
            dispatch_indexed_event(SystemSoundConfirm);
            install_menu_object(new CMenuSelect);
            return SceneSelect;
        }
    }
    if (is_menu_initial_press(ScanEscape, false, false, false))
        return SceneTitle;
    if (get_game_mode() != GAME_MODE_VS_PLAYER) {
        if (character_confirmed[1] == 0)
            inputs[0] = get_selected_input(0);
        else
            inputs[0] = 0;
        if (static_cast<signed char>(character_confirmed[0]) > 0)
            inputs[1] = get_selected_input(0);
        else
            inputs[1] = 0;
        if (character_confirmed[0] == 0 && character_confirmed[1] == 1) {
            inputs[0] = get_selected_input(0);
            inputs[1] = 0;
            character_confirmed[1] = 0;
        }
    } else if (retry_second_input_binding) {
        rebind_selected_input(1, 1);
        CInputManager *second = get_selected_input(1);
        if (second) {
            inputs[0] = get_selected_input(0);
            inputs[1] = second;
            retry_second_input_binding = 0;
        } else if (get_selected_input_source(0) == -1) {
            if (character_confirmed[1] == 0)
                inputs[0] = get_selected_input(0);
            else
                inputs[0] = 0;
            if (static_cast<signed char>(character_confirmed[0]) > 0)
                inputs[1] = get_selected_input(0);
            else
                inputs[1] = 0;
        } else {
            inputs[0] = get_selected_input(0);
            inputs[1] = 0;
        }
    } else {
        inputs[0] = get_selected_input(0);
        inputs[1] = get_selected_input(1);
        if (!inputs[1])
            retry_second_input_binding = 1;
    }
    if (inputs[0])
        character_cursors[0].horizontal.input_counter = &inputs[0]->hold.horizontal;
    else
        character_cursors[0].horizontal.input_counter = 0;
    if (inputs[0])
        character_cursors[0].vertical.input_counter = &inputs[0]->hold.vertical;
    else
        character_cursors[0].vertical.input_counter = 0;
    if (inputs[1])
        character_cursors[1].horizontal.input_counter = &inputs[1]->hold.horizontal;
    else
        character_cursors[1].horizontal.input_counter = 0;
    if (inputs[1])
        character_cursors[1].vertical.input_counter = &inputs[1]->hold.vertical;
    else
        character_cursors[1].vertical.input_counter = 0;
    stage_input.sources.clear();
    if (inputs[0]) {
        CInputManager *input = inputs[0];
        stage_input.sources.push_back(input);
    }
    if (inputs[1]) {
        CInputManager *input = inputs[1];
        stage_input.sources.push_back(input);
    }
    return update_selection();
}
}
