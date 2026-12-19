#pragma once

#include "ui/design/CNumberRuntime.hpp"
#include "ui/design/GuideOverlay.hpp"
#include "ui/menu/Menu.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/scene/Title.hpp"
#include "config/GameConfig.hpp"

#include <deque>
#include <string>

namespace th105 {

struct CNetworkBase;

class CMenuConnect : public Menu {
public:
    CMenuConnect();
    virtual ~CMenuConnect();
    virtual void unknown_menu_method();
    virtual bool update();
    virtual void render();

private:
    void hide_profile_message_43f8d0();
    bool update_state_zero();
    bool update_state_one();
    bool update_state_middle();
    bool update_state_six();

    template <typename T> T &field(unsigned offset)
    {
        return *reinterpret_cast<T *>(reinterpret_cast<unsigned char *>(this) + offset);
    }

    CNetworkBase *network;
    signed char state_008;
    unsigned char substate;
    unsigned char reserved_00a[2];
    TitleDesignResource design;
    ::CDesignObjectBase *items[7];
    unsigned char reserved_05c[4];
    DesignTextureHandle texture_060;
    CTile tile_064;
    CNumber number;
    CSprite sprite_1d4;
    CSprite sprite_268;
    DesignTextureHandle texture_2fc;
    CTile tile_300;
    std::deque<std::string> rows;
    unsigned int reserved_3b8;
    MenuCursorState cursor_3bc;
    unsigned char reserved_3d0[0x20];
    int list_index;
    unsigned char reserved_3f4[4];
    MenuCursorState cursor_3f8;
    MenuCursorState cursor_40c;
    unsigned short address_parts[4];
    unsigned int port;
    std::string endpoint;
    wchar_t endpoint_wide[260];
    unsigned char reserved_650[0x5F8];
    GameConfig *config;
    GuideOverlay guides[8];
};

typedef char ConnectDequeString_size_must_be_0x14[
    sizeof(std::deque<std::string>) == 0x14 ? 1 : -1];
typedef char CMenuConnect_size_must_be_0x118c[
    sizeof(CMenuConnect) == 0x118C ? 1 : -1];

} // namespace th105
