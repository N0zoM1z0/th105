#pragma once

#include "ui/design/GuideOverlay.hpp"
#include "ui/menu/Menu.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/profile/PlayerSlotRecord.hpp"
#include "ui/scene/Title.hpp"

#include <new>

namespace th105 {

struct ProfileStringTemporary;

struct MenuString {
    unsigned int allocator_state;
    union {
        char buffer[16];
        char *allocation;
    } storage;
    unsigned int size;
    unsigned int capacity;

    MenuString()
    {
        capacity = 15;
        size = 0;
        storage.buffer[0] = 0;
    }

    ~MenuString()
    {
        if (capacity >= 16)
            operator delete(storage.allocation);
        capacity = 15;
        size = 0;
        storage.buffer[0] = 0;
    }

    const char *c_str() const
    {
        const char *result = reinterpret_cast<const char *>(this);
        if (capacity >= 16)
            result = storage.allocation;
        else
            result += 4;
        return result;
    }

    MenuString &assign(
        const MenuString &source,
        unsigned int offset = 0,
        unsigned int count = ~0u);
    MenuString &assign(
        const ProfileStringTemporary &source,
        unsigned int offset = 0,
        unsigned int count = ~0u);
};

typedef char MenuString_size_must_be_0x1c[
    sizeof(MenuString) == 0x1C ? 1 : -1];

class CMenuSelect : public Menu {
public:
    CMenuSelect();
    virtual ~CMenuSelect();

    virtual bool update();
    virtual void render();

private:
    bool update_primary_selection();
    bool update_player_assignment();

    signed char state_04;
    unsigned char reserved_05;
    unsigned char reserved_06[2];
    TitleDesignResource design;
    ::CDesignObjectBase *items[8];
    MenuCursorState cursor;
    signed char active_player;
    unsigned char reserved_71[3];
    GuideOverlay guides[2];
};

typedef char CMenuSelect_size_must_be_0x1c4[
    sizeof(CMenuSelect) == 0x1C4 ? 1 : -1];

} // namespace th105
