#include "input/InputButtonIndex.hpp"
#include "ui/profile/ProfileSubmenus.hpp"
#include "ui/design/DesignObjects.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/MenuInputRuntime.hpp"
#include "ui/select/MenuSelect.hpp"
#include "ui/scene/Title.hpp"
#include "input/InputManager.hpp"
#include "input/InputSelection.hpp"

#include <string.h>
#include <cstdlib>
#include "input/DirectInputScanCodes.hpp"

namespace th105 {

signed char __cdecl get_active_input_source();
extern "C" CInputManager *g_active_menu_input;

void __cdecl rebind_selected_input(int slot, signed char prefer_other);

CProfileKeyConfig::CProfileKeyConfig(PlayerSlotRecord *player, int input_slot)
    : keyboard_labels(0), gamepad_labels(0)
{
    typedef char BindingDraftOffsets[
        sizeof(BindingDraft) == sizeof(InputBindings) &&
        offsetof(BindingDraft, source_id) == offsetof(InputBindings, source_id) &&
        offsetof(BindingDraft, codes) == offsetof(InputBindings, up) &&
        offsetof(BindingDraft, codes) + DIRECTION_ROWS * sizeof(int) == offsetof(InputBindings, buttons) &&
        offsetof(CProfileKeyConfig, draft) == 0x2ec ? 1 : -1];

    edited_profile = player;
    live_player_slot = input_slot;
    signed char source = get_active_input_source();
    PlayerSlotRecord *slot = edited_profile;
    if (source == InputSourceKeyboard) {
        memcpy(&draft, &slot->primary, sizeof(slot->primary));
    } else {
        memcpy(&draft, &slot->secondary, sizeof(slot->secondary));
        draft.source_id = source;
    }

    direct_combo_buttons = slot->input_link.direct_combo_buttons;
    held_input_ticks = 1;
    next_binding_row = 0;

    design.load(
        "data/profile/keyconfig/keyconfig.dat");
    design.bind_object_alt(&objects[0], 100);
    design.bind_object_alt(&objects[1], 103);
    objects[0]->enabled = true;
    objects[1]->enabled = true;
    design.bind_object_alt(&objects[2], 120);
    design.bind_object_alt(&objects[3], 121);
    objects[2]->enabled = true;
    objects[3]->enabled = true;

    keyboard_labels = g_title_resource_manager.load_texture(
        "data/profile/keyconfig/010_KeyConfig_moji1.bmp", 0, 0).value;
    keyboard_label_tile.set_texture(keyboard_labels, 0, 0, 64, 16);
    gamepad_labels = g_title_resource_manager.load_texture(
        "data/profile/keyconfig/011_KeyConfig_moji2.bmp", 0, 0).value;
    gamepad_label_tile.set_texture(gamepad_labels, 0, 0, 64, 16);

    if (direct_combo_buttons) {
        objects[2]->set_color(0xff808080u);
        objects[3]->set_color(0xffffffffu);
    } else {
        objects[2]->set_color(0xffffffffu);
        objects[3]->set_color(0xff808080u);
    }

    edited_profile->set_name_color(160, 160, 255);
    guides[0].load(16);
    guides[1].load(17);
    guides[0].visible = true;
}

void CProfileKeyConfig::render()
{
    float cursor_index = static_cast<float>(next_binding_row);
    float cursor_y = static_cast<float>(
        objects[1]->position_y + static_cast<double>(cursor_index) * 20.0);
    float cursor_x = static_cast<float>(
        objects[1]->position_x + static_cast<double>(cursor_index) * 16.0);
    render_cursor(cursor_x, cursor_y, 512.0f);

    design.render();

    float x = static_cast<float>(objects[1]->position_x + 176.0);
    float y = objects[1]->position_y;
    if (draft.source_id == -1) {
        for (int i = 0; i < CAPTURE_ROWS; ++i) {
            if (draft.codes[i] >= 0) {
                keyboard_label_tile.render(
                    x, y, draft.codes[i] % 8, draft.codes[i] / 8);
            }
            x = static_cast<float>(x + 16.0);
            y = static_cast<float>(y + 20.0);
        }
    } else if (draft.source_id >= 0) {
        for (int i = 0; i < DIRECTION_ROWS; ++i) {
            gamepad_label_tile.render(x, y, i, 0);
            x = static_cast<float>(x + 16.0);
            y = static_cast<float>(y + 20.0);
        }
        for (int i = DIRECTION_ROWS; i < CAPTURE_ROWS; ++i) {
            if (draft.codes[i] >= 0) {
                gamepad_label_tile.render(
                    x, y, draft.codes[i] % 4, draft.codes[i] / 4 + 1);
            }
            x = static_cast<float>(x + 16.0);
            y = static_cast<float>(y + 20.0);
        }
    }

    render_profile_player_slot(edited_profile, 0.0f, 0.0f);
    guides[0].render();
    guides[1].render();
}

bool CProfileKeyConfig::update()
{
    guides[0].update();
    guides[1].update();

    if (is_menu_initial_press(ScanEscape, false, false, false)) {
        dispatch_indexed_event(SystemSoundCancel);
        return false;
    }

    if (!capture_binding()) {
        if (std::abs(g_active_menu_input->hold.horizontal) == 1) {
            dispatch_indexed_event(SystemSoundCursor);
            direct_combo_buttons = 1 - direct_combo_buttons;
            if (direct_combo_buttons) {
                objects[2]->set_color(0xff808080u);
                objects[3]->set_color(0xffffffffu);
            } else {
                objects[2]->set_color(0xffffffffu);
                objects[3]->set_color(0xff808080u);
            }
        }

        if (g_active_menu_input->hold.buttons[InputButtonA] == 1) {
            guides[0].visible = false;
            guides[1].visible = true;
            dispatch_indexed_event(SystemSoundConfirm);

            if (draft.source_id == -1)
                memcpy(&edited_profile->primary, &draft, sizeof(edited_profile->primary));
            else
                memcpy(&edited_profile->secondary, &draft, sizeof(edited_profile->secondary));
            edited_profile->input_link.direct_combo_buttons = direct_combo_buttons;

            edited_profile->select_input_source(draft.source_id);
            edited_profile->save_to_profile(0);

            if (live_player_slot == 0) {
                invalidate_selected_input(0);
                rebind_selected_input(live_player_slot, 0);
            } else if (live_player_slot == 1) {
                invalidate_selected_input(1);
                rebind_selected_input(live_player_slot, 1);
            }
            return false;
        }
    }

    return true;
}
} // namespace th105
