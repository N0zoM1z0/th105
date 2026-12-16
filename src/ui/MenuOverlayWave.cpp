#include "Menu.hpp"
#include "MenuConfigPresentation.cpp"
#include "MenuCursor.hpp"
#include "BattleMenuRender.cpp"
#include "GuideOverlay.hpp"
#include "Title.hpp"
#include "UiPrimitives.hpp"
#include "../input/InputManager.hpp"

#include <vector>

extern "C" th105::CInputManager *g_active_menu_input;

namespace th105 {

class CMenuConnect : public Menu {
public:
    virtual ~CMenuConnect();
    virtual void unknown_menu_method();
    virtual bool update();
    virtual void render();

private:
    template <typename T> T &field(unsigned offset)
    {
        return *reinterpret_cast<T *>(
            reinterpret_cast<unsigned char *>(this) + offset);
    }

    bool update_state_zero();
    bool update_state_one();
    bool update_state_middle();
    bool update_state_six();
};

extern UiDesignObject *g_profile_message_main;
void CMenuConnect::unknown_menu_method()
{
    field<unsigned char>(8)=0;
    g_profile_message_main->enabled=false;
    g_scene_mode=22;
}

bool CMenuConnect::update()
{
    GuideOverlay *guide = &field<GuideOverlay>(0xc4c);
    int guide_count = 8;
    do {
        guide->update();
        guide->visible = false;
        ++guide;
    } while (--guide_count);

    UiDesignObject **item = &field<UiDesignObject *>(0x40);
    if (field<signed char>(0x08) != 6) {
        int remaining = 7;
        do {
            (*item)->set_color(0xffffffffu);
            ++item;
        } while (--remaining);
    } else {
        int index = 0;
        do {
            if (field<int>(0x3c8) == index)
                (*item)->set_color(0xffffffffu);
            else
                (*item)->set_color(0xff808080u);
            ++index;
            ++item;
        } while (index < 7);
    }

    switch (field<signed char>(0x08)) {
    case 0:
        field<GuideOverlay>(0xc4c).visible = true;
        return update_state_zero();
    case 1:
        return update_state_one();
    case 2:
    case 3:
    case 4:
    case 5:
        return update_state_middle();
    case 6:
        field<unsigned char>(0xcf4) = 1;
        return update_state_six();
    default:
        return true;
    }
}

} // namespace th105
