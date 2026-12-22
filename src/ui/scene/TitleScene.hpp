#pragma once

#include "Title.hpp"
#include "ui/design/DesignBaseLifetime.hpp"

namespace th105 {

class CTitle : public CSceneBase {
public:
    CTitle();
    virtual ~CTitle();
    virtual int update();
    virtual bool render();
    virtual void unknown_scene_method();
    virtual void on_scene_enter(int previous_scene);
    virtual void on_scene_exit(int next_scene);

    void advance_menu_item_wave();

private:
    DesignTextureHandle background_texture;
    CSprite background_sprite;
    DesignTextureHandle menu_item_texture;
    CSprite menu_item_sprite;
    CTile menu_item_tile;
    CDesignBase design;
    MenuCursorState cursor;
    ::CDesignObjectBase *menu_items[12];
    float menu_item_wave_offsets[12];
    int unread_constructor_value;
    int menu_item_wave_counter;
};

typedef char CTitle_size_must_be_0x28c[sizeof(CTitle) == 0x28c ? 1 : -1];

} // namespace th105
