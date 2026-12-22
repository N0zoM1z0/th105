#include "engine/SceneIds.hpp"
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
#include "input/InputManager.hpp"

#include <vector>

extern "C" th105::CInputManager *g_active_menu_input;

namespace th105 {

extern ::CDesignObjectBase *g_profile_message_main;
void CMenuConnect::on_resume()
{
    state=ConnectMain;
    g_profile_message_main->enabled=false;
    g_scene_mode=SceneNoRequest;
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
    if (state != ConnectProfileSelect) {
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
    case ConnectMain:
        guides[0].visible = true;
        return update_main_menu();
    case ConnectHost:
        return update_host();
    case ConnectJoinByAddress:
    case ConnectJoinFromList:
    case ConnectJoinFromHistory:
    case ConnectJoinFromClipboard:
        return update_join();
    case ConnectProfileSelect:
        guides[1].visible = true;
        return update_profile_choice();
    default:
        return true;
    }
}

} // namespace th105
