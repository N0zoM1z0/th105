#pragma once

#include "ui/menu/Menu.hpp"
#include "ui/design/GuideOverlay.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/design/DesignBaseLifetime.hpp"
#include "engine/Sprite.hpp"
#include <stddef.h>
#include "ui/menu/ConfigClose.hpp"

namespace th105 {

struct GameConfig;

class CMenuConfig : public Menu {
public:
    CMenuConfig();
    virtual ~CMenuConfig();
    virtual bool update();
    virtual void render();

    GameConfig *config;
    GuideOverlay guide;
    bool option;
    DesignTextureHandle meter_texture;
    CSprite volume_meters[2];
    unsigned meter_texture_width;
    unsigned meter_texture_height;
    CDesignBase design;
    unsigned char unused_tail[8];
    ::CDesignObjectBase *setting_rows[6];
    ::CDesignObjectBase *difficulty_labels[4];
    ::CDesignObjectBase *meter_and_display_objects[4];
    ::CDesignObjectBase *replay_save_labels[2];
    MenuCursorState setting_cursor;
    MenuCursorState value_cursor;

private:
    enum SettingRow {
        DIFFICULTY_ROW = 0,
        BGM_VOLUME_ROW = 1,
        SE_VOLUME_ROW = 2,
        DISPLAY_MODE_ROW = 3,
        REPLAY_SAVE_ROW = 4,
        EXIT_ROW = 5,
        SETTING_ROW_COUNT = 6
    };

    enum MeterAnchorOrDisplayLabel {
        BGM_METER_ANCHOR = 0,
        SE_METER_ANCHOR = 1,
        FULLSCREEN_LABEL = 2,
        WINDOWED_LABEL = 3
    };

    void refresh_setting_value(int row);
};

typedef char MenuConfigLayout[offsetof(CMenuConfig, config) == 0x04 &&
                                      offsetof(CMenuConfig, meter_texture) == 0xb4 &&
                                      offsetof(CMenuConfig, volume_meters) == 0xb8 &&
                                      offsetof(CMenuConfig, design) == 0x1e8 &&
                                      offsetof(CMenuConfig, setting_rows) == 0x224 &&
                                      offsetof(CMenuConfig, setting_cursor) == 0x264 &&
                                      offsetof(CMenuConfig, value_cursor) == 0x278 &&
                                      sizeof(CMenuConfig) == 0x28c
                                  ? 1
                                  : -1];

} // namespace th105
