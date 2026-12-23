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
#include "network/NetworkDerivedConstructor.hpp"
#include "network/NetworkSessionClear.hpp"
#include "ui/connect/ConnectConfigFile.hpp"
#include "ui/connect/ConnectKey.hpp"
#include "ui/menu/ConfigClose.hpp"
#include "ui/menu/MenuSceneData.hpp"
#include "ui/profile/ProfileUiStorage.hpp"

namespace th105 {

extern "C" const char connect_enable_prompt[];
extern "C" const char connect_waiting_message[];
extern "C" const char connect_address_result[];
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

} // namespace th105
