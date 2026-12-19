#pragma once

#include "ui/menu/Menu.hpp"
#include "ui/design/GuideOverlay.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/design/DesignBaseLifetime.hpp"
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

    GameConfig *config;
    GuideOverlay guide;
    bool option;
    DesignTextureHandle texture;
    CSprite sprites[2];
    unsigned grid_width;
    unsigned grid_height;
    CDesignBase design;
    unsigned char unknown_21c[8];
    ::CDesignObjectBase *items[6];
    ::CDesignObjectBase *option_objects[4];
    ::CDesignObjectBase *window_objects[4];
    ::CDesignObjectBase *option_toggle_objects[2];
    MenuCursorState primary_264;
    MenuCursorState secondary;

private:
    void update_secondary_for_primary(int primary);
};

typedef char MenuConfigLayout[
    offsetof(CMenuConfig, config) == 0x04 &&
    offsetof(CMenuConfig, texture) == 0xb4 &&
    offsetof(CMenuConfig, sprites) == 0xb8 &&
    offsetof(CMenuConfig, design) == 0x1e8 &&
    offsetof(CMenuConfig, items) == 0x224 &&
    offsetof(CMenuConfig, primary_264) == 0x264 &&
    offsetof(CMenuConfig, secondary) == 0x278 &&
    sizeof(CMenuConfig) == 0x28c ? 1 : -1];

void close_config_menu();

} // namespace th105
