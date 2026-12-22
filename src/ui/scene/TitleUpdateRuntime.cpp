#include "engine/SceneIds.hpp"
#include "ui/scene/TitleScene.hpp"
#include "battle/GameMode.hpp"
#include "ui/menu/MenuConfig.hpp"
#include "ui/connect/MenuConnect.hpp"
#include "ui/menu/MenuMusic.hpp"
#include "ui/profile/ProfileMenu.hpp"
#include "ui/replay/ReplayMenu.hpp"
#include "ui/menu/ResultMenu.hpp"
#include "ui/select/UiMenuStackControl.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "audio/BgmTransition.hpp"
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

typedef char ConnectSize[sizeof(CMenuConnect) == 0x118C ? 1 : -1];
typedef char ReplaySize[sizeof(CMenuReplay) == 0x280 ? 1 : -1];
typedef char ResultSize[sizeof(CMenuResult) == 0x1148 ? 1 : -1];
typedef char ProfileSize[sizeof(CProfileMenu) == 0x8EC ? 1 : -1];

enum TitleMenuItem {
    TitleStory,
    TitleArcade,
    TitleVsCom,
    TitleVsPlayer,
    TitleNetwork,
    TitlePractice,
    TitleReplay,
    TitleMusicRoom,
    TitleResult,
    TitleProfile,
    TitleConfig,
    TitleExit
};

int CTitle::update()
{
    advance_menu_item_wave();

    switch (g_scene_mode) {
    case SceneSelectSV:
        prepare_title_match_mode(GAME_MODE_NETWORK_SERVER, SESSION_REPLAY_RECORD);
        return SceneSelectSV;
    case SceneSelectCL:
        prepare_title_match_mode(GAME_MODE_NETWORK_CLIENT, SESSION_REPLAY_RECORD);
        return SceneSelectCL;
    case SceneLoadingWatch:
        prepare_title_match_mode(GAME_MODE_NETWORK_WATCH, SESSION_REPLAY_PLAYBACK);
        return SceneLoadingWatch;
    case SceneLoading:
        if (g_next_scene_mode != GAME_MODE_SPELL_PRACTICE) {
            if (get_player2_input()->header.game_mode == GAME_MODE_STORY)
                prepare_title_match_mode(GAME_MODE_STORY, SESSION_REPLAY_PLAYBACK);
            else
                prepare_title_match_mode(GAME_MODE_VS_PLAYER, SESSION_REPLAY_PLAYBACK);
        }
        fade_bgm(1000, 0);
        return SceneLoading;
    default: break;
    }

    if (has_menu_above_suspended())
        return SceneTitle;

    HoldCounters *input = get_combined_menu_hold_counters();
    if (cursor.update())
        dispatch_indexed_event(0x27);

    if (input->buttons[0] == 1) {
        dispatch_indexed_event(0x28);
        switch (cursor.selection) {
        case TitleStory:
            prepare_title_match_mode(GAME_MODE_STORY, SESSION_REPLAY_RECORD);
            return SceneSelectScenario;
        case TitleArcade:
            prepare_title_match_mode(GAME_MODE_ARCADE, SESSION_REPLAY_NONE);
            return SceneSelect;
        case TitleVsCom:
            prepare_title_match_mode(GAME_MODE_VS_COM, SESSION_REPLAY_RECORD);
            return SceneSelect;
        case TitleVsPlayer:
            prepare_title_match_mode(GAME_MODE_VS_PLAYER, SESSION_REPLAY_RECORD);
            return SceneSelect;
        case TitleNetwork: install_menu_object(new CMenuConnect()); break;
        case TitlePractice:
            prepare_title_match_mode(GAME_MODE_PRACTICE, SESSION_REPLAY_NONE);
            return SceneSelect;
        case TitleReplay: install_menu_object(new CMenuReplay()); break;
        case TitleMusicRoom: install_menu_object(new CMenuMusic()); break;
        case TitleResult: install_menu_object(new CMenuResult()); break;
        case TitleProfile: install_menu_object(new CProfileMenu()); break;
        case TitleConfig: install_menu_object(new CMenuConfig()); break;
        case TitleExit: return SceneExit;
        default: break;
        }
    }

    if (input->buttons[1] == 1) {
        dispatch_indexed_event(0x29);
        cursor.selection = TitleExit;
    }
    return SceneTitle;
}

} // namespace th105
