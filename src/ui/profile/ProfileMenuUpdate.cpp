#include "ProfileMenu.hpp"
#include "ui/design/DesignObjects.hpp"

namespace th105 {

bool CProfileMenu::update()
{
    ::CDesignObjectBase **item = items;
    if (state_340 == 0) {
        int count = 7;
        do {
            (*item)->set_color(0xFFFFFFFF);
            ++item;
            --count;
        } while (count != 0);
    } else {
        int index = 0;
        do {
            if (cursor.selection == index)
                (*item)->set_color(0xFFFFFFFF);
            else
                (*item)->set_color(0xFF808080);
            ++index;
            ++item;
        } while (index < 7);
    }

    GuideOverlay *guide = guides;
    int guide_count = 5;
    do {
        guide->update();
        guide->visible = false;
        ++guide;
        --guide_count;
    } while (guide_count != 0);

    switch (state_340) {
    case 0:
        return update_primary();
    case 1:
        return update_create();
    case 2:
        return update_deck_edit();
    case 4:
        return update_copy();
    case 5:
        return update_delete();
    case 6:
        return update_rename();
    case 3:
        return update_key_config();
    default:
        return true;
    }
}

} // namespace th105
