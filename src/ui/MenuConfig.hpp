#pragma once

#include "ui/Menu.hpp"
#include "ui/GuideOverlay.hpp"
#include "ui/MenuCursor.hpp"
#include "ui/DesignBaseLifetime.hpp"
#include "engine/Sprite.hpp"
#include <stddef.h>

namespace th105 {

struct GameConfig;

class CMenuConfig : public Menu {
public:
    CMenuConfig();
    virtual ~CMenuConfig();
    virtual bool update();
    virtual void render();

    GameConfig *config_004;
    GuideOverlay guide_008;
    bool option_b0;
    DesignTextureHandle texture_b4;
    CSprite sprites_b8[2];
    unsigned grid_width_1e0;
    unsigned grid_height_1e4;
    CDesignBase design_1e8;
    unsigned char unknown_21c[8];
    UiDesignObject *items_224[6];
    UiDesignObject *option_objects_23c[4];
    UiDesignObject *window_objects_24c[4];
    UiDesignObject *option_toggle_objects_25c[2];
    MenuCursorState primary_264;
    MenuCursorState secondary_278;

private:
    void update_secondary_for_primary(int primary);
};

typedef char MenuConfigLayout[
    offsetof(CMenuConfig, config_004) == 0x04 &&
    offsetof(CMenuConfig, texture_b4) == 0xb4 &&
    offsetof(CMenuConfig, sprites_b8) == 0xb8 &&
    offsetof(CMenuConfig, design_1e8) == 0x1e8 &&
    offsetof(CMenuConfig, items_224) == 0x224 &&
    offsetof(CMenuConfig, primary_264) == 0x264 &&
    offsetof(CMenuConfig, secondary_278) == 0x278 &&
    sizeof(CMenuConfig) == 0x28c ? 1 : -1];

void close_config_menu();

} // namespace th105
