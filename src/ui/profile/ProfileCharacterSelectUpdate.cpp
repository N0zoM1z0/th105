#include "ProfileSubmenus.hpp"
#include "ProfileDeckEdit.hpp"
#include "ui/design/GuideOverlay.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/UiPrimitives.hpp"
#include "input/InputManager.hpp"

#include <stddef.h>

extern "C" th105::CInputManager *g_active_menu_input;

namespace th105 {

struct PlayerSlotRecord;

void __cdecl dispatch_indexed_event(unsigned index);
bool __cdecl is_menu_initial_press(
    unsigned char key, bool modifier0, bool modifier1, bool modifier2);
void __cdecl install_menu_object(void *object);

bool CProfileCharacterSelect::update()
{
    guide.update();

    CInputManager *input = g_active_menu_input;
    if (input->hold.buttons[0] == 1) {
        dispatch_indexed_event(0x28);
        if (row_1c8.selection < item_count) {
            CProfileDeckEdit *menu = new CProfileDeckEdit(
                player_9c, character, &stand);
            install_menu_object(menu);
            return true;
        }
        return false;
    } else if (
        input->hold.buttons[1] == 1 ||
        is_menu_initial_press(1, false, false, false)) {
        dispatch_indexed_event(0x29);
        return false;
    }

    MenuCursorState *cursor = &column;
    unsigned char changed = static_cast<unsigned char>(2 * cursor[1].update());
    changed = static_cast<unsigned char>(changed | cursor[0].update());
    if (changed != 0) {
        dispatch_indexed_event(0x27);
        int const count = item_count;
        int const row = row_1c8.selection;
        if (row >= count - 1)
            column.selection = 0;
        character = column.selection + 2 * row;
        if (row == count)
            character = -1;
        refresh_character_preview();
    }

    return true;
}

} // namespace th105
