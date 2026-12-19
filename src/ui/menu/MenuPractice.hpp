#pragma once

#include "ui/design/DesignBaseLifetime.hpp"
#include "ui/design/GuideOverlay.hpp"
#include "Menu.hpp"
#include "MenuCursor.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/UiPrimitives.hpp"
#include "ui/design/Tile.hpp"

#include <vector>

namespace th105 {

struct PracticeBattleSettingsView {
    unsigned char unknown_000[0x0c];
    int category_value[8];
};

struct PracticeOwnerView {
    unsigned char unknown_000[0x84];
    int menu_state;
};

// Current RTTI owns a 0x288 CMenuPractice.  Constructor/destructor xrefs and
// the already exact render close every member boundary below.  Keep this as
// the shared source layout instead of reintroducing offset-only facades.
class CMenuPractice : public Menu {
public:
    explicit CMenuPractice(PracticeOwnerView *owner);
    virtual ~CMenuPractice();
    virtual bool update();
    virtual void render();

    void configure_subcursor(int category);

    template <typename T> T &field(unsigned offset)
    {
        return *reinterpret_cast<T *>(
            reinterpret_cast<unsigned char *>(this) + offset);
    }

    PracticeBattleSettingsView *settings;
    GuideOverlay guide;
    unsigned char field_0b0;
    unsigned char reserved_0b1[3];
    DesignTextureHandle texture;
    CTile weather_tile;
    unsigned int unknown_15c;
    CDesignBase design;
    ::CDesignObjectBase *category_items[10];
    std::vector<::CDesignObjectBase *> groups[10];
    MenuCursorState cursors[2];
    PracticeOwnerView *owner_284;
};

typedef char CMenuPractice_vector_size_must_be_0x10[
    sizeof(std::vector<::CDesignObjectBase *>) == 0x10 ? 1 : -1];
typedef char CMenuPractice_size_must_be_0x288[
    sizeof(CMenuPractice) == 0x288 ? 1 : -1];

} // namespace th105
