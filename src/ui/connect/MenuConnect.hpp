#pragma once

#include "ui/design/CNumber.hpp"
#include "ui/design/GuideOverlay.hpp"
#include "ui/menu/Menu.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/scene/Title.hpp"
#include "config/GameConfig.hpp"

#include <deque>
#include <string>
#include <stddef.h>

namespace th105 {

struct CNetworkBase;

// CMenuConnect::state: the main menu or the item running.
enum ConnectMenuState {
    ConnectMain = 0,
    ConnectHost = 1,
    ConnectJoinByAddress = 2,
    ConnectJoinFromList = 3,
    ConnectJoinFromHistory = 4,
    ConnectJoinFromClipboard = 5,
    ConnectProfileSelect = 6,
};

// Main menu rows; row n runs state n + 1.
enum ConnectMainItem {
    ConnectItemHost,
    ConnectItemAddress,
    ConnectItemList,
    ConnectItemHistory,
    ConnectItemClipboard,
    ConnectItemProfile,
    ConnectItemBack,
};

// substate while hosting.
enum ConnectHostStep {
    HostDone = -1,
    HostEditPort = 0,
    HostAskWatchers = 1,
    HostWaiting = 2,
};

// substate while joining.
enum ConnectJoinStep {
    JoinDone = -1,
    JoinChooseEndpoint = 0,
    JoinPromptRole = 1,
    JoinAwaitRole = 2,
    JoinAsPlayer = 3,
    JoinOfferWatch = 5,
    JoinAsWatcher = 6,
    JoinFailed = 10,
};

// The network menu. Its seven items (state 0) host a match (state 1), join
// one at an address typed in (2), picked from address.txt (3) or from the
// connection history (4), or read from the clipboard (5), and choose the
// profile (6). The substate steps through each item's prompts.
class CMenuConnect : public Menu {
public:
    CMenuConnect();
    virtual ~CMenuConnect();
    virtual void on_resume();
    virtual bool update();
    virtual void render();

private:
    bool update_main_menu();
    bool update_host();
    bool update_join();
    bool update_profile_choice();

    unsigned int begin_port_edit();
    void begin_address_edit();
    int edit_port();
    int edit_address();
    bool start_hosting();
    char start_joining();
    void update_join_address();
    void update_join_list();
    void update_join_clipboard();
    int select_list_entry();
    bool load_address_list();
    bool load_history_list();
    void parse_endpoint(const std::string &endpoint);
    void remember_endpoint();

public:
    CNetworkBase *network;
    signed char state;
    signed char substate;
    CDesignBase design;
    ::CDesignObjectBase *items[7];
    unsigned char unused_before_glyphs[4];
    // Digits, the column marker and the address frame, drawn from one text
    // texture.
    DesignTextureHandle glyph_texture;
    CTile glyph_tile;
    CNumber number;
    CSprite column_marker;
    CSprite address_frame;
    // The address list or connection history being picked from.
    DesignTextureHandle list_texture;
    CTile list_tile;
    std::deque<std::string> list_rows;
    // The joining side's answer to "play a match?" (0 watches).
    unsigned char join_as_player;
    // The hosting side's answer to "allow watchers?".
    unsigned char allow_watchers;
    MenuCursorState main_cursor;
    unsigned char unused_cursor[0x14];
    MenuCursorState list_cursor;
    // The digit editors: [0] picks the column, [1] its digit (9 - value).
    MenuCursorState editor_cursors[2];
    unsigned short address[4];
    unsigned int port;
    std::string host;
    wchar_t endpoint_text[260];
    unsigned char unused_before_config[0x5F8];
    GameConfig *config;
    GuideOverlay guides[8];
};

typedef char ConnectDequeString_size_must_be_0x14[sizeof(std::deque<std::string>) == 0x14 ? 1 : -1];
typedef char CMenuConnectLayout
    [offsetof(CMenuConnect, network) == 0x004 && offsetof(CMenuConnect, state) == 0x008 &&
             offsetof(CMenuConnect, substate) == 0x009 && offsetof(CMenuConnect, items) == 0x040 &&
             offsetof(CMenuConnect, glyph_texture) == 0x060 &&
             offsetof(CMenuConnect, column_marker) == 0x1d4 &&
             offsetof(CMenuConnect, address_frame) == 0x268 &&
             offsetof(CMenuConnect, list_texture) == 0x2fc &&
             offsetof(CMenuConnect, list_rows) == 0x3a4 &&
             offsetof(CMenuConnect, join_as_player) == 0x3b8 &&
             offsetof(CMenuConnect, allow_watchers) == 0x3b9 &&
             offsetof(CMenuConnect, main_cursor) == 0x3bc &&
             offsetof(CMenuConnect, list_cursor) == 0x3e4 &&
             offsetof(CMenuConnect, editor_cursors) == 0x3f8 &&
             offsetof(CMenuConnect, address) == 0x420 && offsetof(CMenuConnect, port) == 0x428 &&
             offsetof(CMenuConnect, host) == 0x42c &&
             offsetof(CMenuConnect, endpoint_text) == 0x448 &&
             offsetof(CMenuConnect, config) == 0xc48 && offsetof(CMenuConnect, guides) == 0xc4c &&
             sizeof(CMenuConnect) == 0x118C
         ? 1
         : -1];

} // namespace th105
