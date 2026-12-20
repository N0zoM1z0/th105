#pragma once
#include "input/MenuInputRuntime.hpp"
#include "audio/IndexedSoundEvents.hpp"

#include "MenuConnect.hpp"
#include "ConnectConfigFile.hpp"
#include "ui/design/GuideOverlay.hpp"
#include "ui/menu/Menu.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/select/MenuSelect.hpp"
#include "input/InputManager.hpp"
#include "input/InputSelection.hpp"
#include "network/NetworkOwners.hpp"

namespace th105 {

extern "C" CInputManager *g_active_menu_input;
extern "C" void __cdecl clear_network_session();
void close_config_menu();
extern "C" int g_next_scene_mode;
extern ::CDesignObjectBase *g_profile_message_main;

extern "C" const char connect_enable_prompt[];
extern "C" const char connect_waiting_message[];
extern "C" const char connect_address_result[];
extern "C" const char connect_config_file[];
extern "C" const char connect_config_section[];
extern "C" const char connect_config_key_port[];

// What a joining peer sends with its request: whether it plays, and its
// profile name when it does.
struct ConnectJoinRequest {
    unsigned char as_player;
    unsigned char name_length;
    char name[38];
};

typedef char ConnectJoinRequest_size_must_be_0x28[
    sizeof(ConnectJoinRequest) == 0x28 ? 1 : -1];

CNetworkBase *__cdecl create_connect_session();
CNetworkBase *__cdecl create_connect_client();
NetworkProtocolKey __cdecl get_connect_key();

} // namespace th105
