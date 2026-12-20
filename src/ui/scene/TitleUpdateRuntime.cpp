#include "ui/scene/TitleScene.hpp"
#include "battle/GameMode.hpp"
#include "ui/menu/MenuConfig.hpp"
#include "ui/connect/MenuConnect.hpp"
#include "ui/menu/MenuMusic.hpp"
#include "ui/profile/ProfileMenu.hpp"
#include "ui/replay/ReplayMenu.hpp"
#include "ui/menu/ResultMenu.hpp"
#include "ui/select/UiSelectionState.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/MenuInputRuntime.hpp"
#include "input/Input.hpp"
#include "input/ReplayStorage.hpp"
#include <new>

namespace th105 {

// CTitle's two-level state machine: scene-mode transition dispatch first,
// then the MenuCursorState-owned title selection. Typed new expressions keep
// all six target allocation-cleanup states compiler-generated.
extern "C" int g_scene_mode;
extern "C" int g_next_scene_mode;

void __cdecl prepare_title_match_mode(int game_mode, int setup_option);
void __cdecl fade_bgm(int duration, int target);

typedef char ConnectSize[sizeof(CMenuConnect) == 0x118C ? 1 : -1];
typedef char ReplaySize[sizeof(CMenuReplay) == 0x280 ? 1 : -1];
typedef char ResultSize[sizeof(CMenuResult) == 0x1148 ? 1 : -1];
typedef char ProfileSize[sizeof(CProfileMenu) == 0x8EC ? 1 : -1];

int CTitle::update()
{
    advance_menu_item_wave();

    switch (g_scene_mode) {
    case 8:
        prepare_title_match_mode(GAME_MODE_NETWORK_SERVER, SESSION_REPLAY_RECORD);
        return 8;
    case 9:
        prepare_title_match_mode(GAME_MODE_NETWORK_CLIENT, SESSION_REPLAY_RECORD);
        return 9;
    case 12:
        prepare_title_match_mode(GAME_MODE_NETWORK_WATCH, SESSION_REPLAY_PLAYBACK);
        return 12;
    case 6:
        if (g_next_scene_mode != 7) {
            if (get_player2_input()->header.game_mode == GAME_MODE_STORY)
                prepare_title_match_mode(GAME_MODE_STORY, SESSION_REPLAY_PLAYBACK);
            else
                prepare_title_match_mode(GAME_MODE_VS_PLAYER, SESSION_REPLAY_PLAYBACK);
        }
        fade_bgm(1000, 0);
        return 6;
    default: break;
    }

    if (has_ui_selection_state_changed())
        return 2;

    HoldCounters *input = get_combined_menu_hold_counters();
    if (cursor.update())
        dispatch_indexed_event(0x27);

    if (input->buttons[0] == 1) {
        dispatch_indexed_event(0x28);
        switch (cursor.selection) {
        case 0:
            prepare_title_match_mode(GAME_MODE_STORY, SESSION_REPLAY_RECORD);
            return 16;
        case 1:
            prepare_title_match_mode(GAME_MODE_ARCADE, SESSION_REPLAY_NONE);
            return 3;
        case 2:
            prepare_title_match_mode(GAME_MODE_VS_COM, SESSION_REPLAY_RECORD);
            return 3;
        case 3:
            prepare_title_match_mode(GAME_MODE_VS_PLAYER, SESSION_REPLAY_RECORD);
            return 3;
        case 4: install_menu_object(new CMenuConnect()); break;
        case 5:
            prepare_title_match_mode(GAME_MODE_PRACTICE, SESSION_REPLAY_NONE);
            return 3;
        case 6: install_menu_object(new CMenuReplay()); break;
        case 7: install_menu_object(new CMenuMusic()); break;
        case 8: install_menu_object(new CMenuResult()); break;
        case 9: install_menu_object(new CProfileMenu()); break;
        case 10: install_menu_object(new CMenuConfig()); break;
        case 11: return -1;
        default: break;
        }
    }

    if (input->buttons[1] == 1) {
        dispatch_indexed_event(0x29);
        cursor.selection = 11;
    }
    return 2;
}

} // namespace th105
