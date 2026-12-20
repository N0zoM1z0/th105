#include "Menu.hpp"
#include "ui/connect/MenuConnect.hpp"
#include "ui/design/DesignObjects.hpp"
#ifndef TH105_MENU_OVERLAY_LEAVES_ELSEWHERE
#include "MenuConfigPresentation.cpp"
#include "BattleMenuRender.cpp"
#endif
#include "MenuCursor.hpp"
#include "ui/design/GuideOverlay.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/UiPrimitives.hpp"
#include "input/InputManager.hpp"

#include <vector>

extern "C" th105::CInputManager *g_active_menu_input;

namespace th105 {

extern ::CDesignObjectBase *g_profile_message_main;
void CMenuConnect::unknown_menu_method()
{
    state=0;
    g_profile_message_main->enabled=false;
    g_scene_mode=22;
}

bool CMenuConnect::update()
{
    GuideOverlay *guide = guides;
    int guide_count = 8;
    do {
        guide->update();
        guide->visible = false;
        ++guide;
    } while (--guide_count);

    ::CDesignObjectBase **item = items;
    if (state != 6) {
        int remaining = 7;
        do {
            (*item)->set_color(0xffffffffu);
            ++item;
        } while (--remaining);
    } else {
        int index = 0;
        do {
            if (main_cursor.selection == index)
                (*item)->set_color(0xffffffffu);
            else
                (*item)->set_color(0xff808080u);
            ++index;
            ++item;
        } while (index < 7);
    }

    switch (state) {
    case 0:
        guides[0].visible = true;
        return update_main_menu();
    case 1:
        return update_host();
    case 2:
    case 3:
    case 4:
    case 5:
        return update_join();
    case 6:
        guides[1].visible = true;
        return update_profile_choice();
    default:
        return true;
    }
}

} // namespace th105
