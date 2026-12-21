#include "ProfileMenu.hpp"
#include "ui/design/DesignObjects.hpp"

namespace th105 {

bool CProfileMenu::update()
{
    ::CDesignObjectBase **item = items;
    if (operation == OP_ACTION_LIST) {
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

    switch (operation) {
    case OP_ACTION_LIST:
        return update_primary();
    case OP_CREATE:
        return update_create();
    case OP_EDIT_DECK:
        return update_deck_edit();
    case OP_COPY:
        return update_copy();
    case OP_DELETE:
        return update_delete();
    case OP_RENAME:
        return update_rename();
    case OP_CONFIGURE_KEYS:
        return update_key_config();
    default:
        return true;
    }
}

} // namespace th105
