#pragma once

#include "ui/design/DesignBaseLifetime.hpp"
#include "ui/design/GuideOverlay.hpp"
#include "Menu.hpp"
#include "MenuCursor.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/Tile.hpp"

#include "battle/SharedBattle.hpp"
#include <vector>

namespace th105 {

struct CBattleManagerBase;

// CMenuPractice, 0x288 bytes.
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
    unsigned char unread_constructor_flag;
    DesignTextureHandle texture;
    CTile weather_tile;
    unsigned int unused_after_tile;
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
