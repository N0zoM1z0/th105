#include "battle/BattleManagerBase.hpp"
#include "ui/menu/MenuPractice.hpp"
#include "ui/design/DesignObjects.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/MenuInputRuntime.hpp"
#include "input/InputManager.hpp"
extern "C" th105::CInputManager *g_active_menu_input;
namespace th105 {
bool CMenuPractice::update()
{
    if (owner_284->scene_result)
        return true;
    guide.update();
    HoldCounters *input = &g_active_menu_input->hold;
    if (cursors[0].update()) {
        dispatch_indexed_event(39);
        configure_subcursor(cursors[0].selection);
    } else if (cursors[1].update() && !input->vertical) {
        dispatch_indexed_event(39);
        int category = cursors[0].selection;
        if (category >= 1 && category <= 7)
            settings->options[category] = cursors[1].selection;
    } else if (input->buttons[0] == 1) {
        dispatch_indexed_event(40);
        int category = cursors[0].selection;
        if (category == 8)
            owner_284->scene_result = 1;
        else if (category == 9)
            owner_284->scene_result = 2;
        else
            return false;
    } else if (input->buttons[1] == 1 || is_menu_initial_press(1, 0, 0, 0)) {
        dispatch_indexed_event(41);
        return false;
    }
    for (int category = 2; category < 8; ++category) {
        for (unsigned int i = 0; i < groups[category].size(); ++i) {
            if (i == static_cast<unsigned int>(settings->options[category]))
                groups[category][i]->set_color(0xffffffffu);
            else
                groups[category][i]->set_color(0xff808080u);
        }
    }
    return true;
}
}
