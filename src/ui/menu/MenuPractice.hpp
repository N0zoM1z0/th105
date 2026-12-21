#pragma once

#include "ui/design/DesignBaseLifetime.hpp"
#include "ui/design/GuideOverlay.hpp"
#include "Menu.hpp"
#include "MenuCursor.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/UiPrimitives.hpp"
#include "ui/design/Tile.hpp"

#include "battle/SharedBattleRuntime.hpp"
#include <vector>

namespace th105 {

struct CBattleManagerBase;

// Current RTTI owns a 0x288 CMenuPractice.  Constructor/destructor xrefs and
// the already exact render close every member boundary below.  Keep this as
// the shared source layout instead of reintroducing offset-only facades.
class CMenuPractice : public Menu {
public:
    explicit CMenuPractice(CBattleManagerBase *owner);
    virtual ~CMenuPractice();
    virtual bool update();
    virtual void render();

    enum Row {
        ResumeRow = 0,
        WeatherRow = 1,
        SpiritRow = 2,
        StanceRow = 3,
        MovementRow = 4,
        GuardRow = 5,
        CounterHitRow = 6,
        RecoveryRow = 7,
        ExitToSelectRow = 8,
        ExitToTitleRow = 9,
        RowCount = 10
    };
    enum CursorIndex { RowCursor, OptionCursor };

    void configure_subcursor(int row);

    PracticeSettings *settings;
    GuideOverlay guide;
    unsigned char field_0b0;
    unsigned char reserved_0b1[3];
    DesignTextureHandle texture;
    CTile weather_tile;
    unsigned int unknown_15c;
    CDesignBase design;
    ::CDesignObjectBase *row_items[RowCount];
    std::vector<::CDesignObjectBase *> option_items[RowCount];
    MenuCursorState cursors[2];
    CBattleManagerBase *battle; // Borrowed from the battle that opened the menu.
};

typedef char CMenuPractice_vector_size_must_be_0x10[
    sizeof(std::vector<::CDesignObjectBase *>) == 0x10 ? 1 : -1];
typedef char CMenuPractice_size_must_be_0x288[
    sizeof(CMenuPractice) == 0x288 ? 1 : -1];

} // namespace th105
