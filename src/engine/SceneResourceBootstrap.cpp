#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "battle/WeatherIds.hpp"
#include <cstring>
#include <deque>
#include <map>
#include <string>
#include <vector>
#include "input/MenuInput.hpp"
#include "config/GameConfig.hpp"
#include "battle/effects/WeatherBanners.hpp"
#include "battle/CBaseEffectLifetime.hpp"
#include "battle/fighter/CharacterStageBgmMaps.hpp"
#include "config/ScoreData.hpp"
#include "ui/menu/ConfigAudioHelpers.hpp"
#include "ui/CommonSpellResources.hpp"
#include "ui/profile/ProfileUiInfrastructure.hpp"
#include "audio/BgmService.hpp"
#include "input/DirectInputScanCodes.hpp"
#include "characters/CharacterIds.hpp"
#include "platform/ApplicationStartupData.hpp"
#include "ui/profile/GameConfigProfileStartup.hpp"
#include "engine/SceneResourceBootstrap.hpp"
#include "battle/StageIds.hpp"
#include "characters/tomori/TomoriActions.hpp"

// The deque body is visible, but both calls remain.
template __declspec(noinline) void std::deque<CInputManager *>::push_back(CInputManager *const &);

namespace th105 {

void __cdecl initialize_scene_resources()
{
    char names[15][16] = {"sfjnv",  "nbsjtb",  "tblvzb",  "bmjdf",  "qbudipvmj",
                          "zpvnv",  "sfnjmjb", "zvzvlp",  "zvlbsj", "tvjlb",
                          "vepohf", "bzb",     "lpnbdij", "jlv",    "ufotij"};
    for (int character = 0; character < CharacterCount; ++character) {
        for (unsigned offset = 0; offset < std::strlen(names[character]); ++offset)
            --names[character][offset];
        g_scenario_event_name_map.insert(
            std::pair<int, std::string>(character, std::string(names[character])));
    }

    g_scenario_event_name_map.insert(
        std::pair<int, std::string>(CharacterTomori, std::string("tomori")));
    g_character_stages.insert(
        std::pair<int, unsigned char>(CharacterTomori, StageHakugyokurouGarden));
    g_character_bgms.insert(std::pair<int, unsigned char>(CharacterTomori, BgmYukari));

    g_character_stages.insert(std::pair<int, unsigned char>(CharacterReimu, StageCollapsedShrine));
    g_character_stages.insert(
        std::pair<int, unsigned char>(CharacterMarisa, StageKirisameMagicShop));
    g_character_stages.insert(
        std::pair<int, unsigned char>(CharacterSakuya, StageScarletClockTower));
    g_character_stages.insert(std::pair<int, unsigned char>(CharacterAlice, StageForestOfDolls));
    g_character_stages.insert(
        std::pair<int, unsigned char>(CharacterPatchouli, StageScarletLibrary));
    g_character_stages.insert(std::pair<int, unsigned char>(CharacterYoumu, StageNetherworld));
    g_character_stages.insert(std::pair<int, unsigned char>(CharacterRemilia, StageScarletLobby));
    g_character_stages.insert(
        std::pair<int, unsigned char>(CharacterYuyuko, StageHakugyokurouGarden));
    g_character_stages.insert(std::pair<int, unsigned char>(CharacterYukari, StageCollapsedShrine));
    g_character_stages.insert(std::pair<int, unsigned char>(CharacterSuika, StageBhavaAgra));
    g_character_stages.insert(std::pair<int, unsigned char>(CharacterUdonge, StageBambooForest));
    g_character_stages.insert(std::pair<int, unsigned char>(CharacterAya, StageYoukaiMountain));
    g_character_stages.insert(std::pair<int, unsigned char>(CharacterKomachi, StageGenbuRavine));
    g_character_stages.insert(std::pair<int, unsigned char>(CharacterIku, StageSeaOfClouds));
    g_character_stages.insert(std::pair<int, unsigned char>(CharacterTenshi, StageBhavaAgra));

    g_character_bgms.insert(std::pair<int, unsigned char>(CharacterReimu, BgmReimu));
    g_character_bgms.insert(std::pair<int, unsigned char>(CharacterMarisa, BgmMarisa));
    g_character_bgms.insert(std::pair<int, unsigned char>(CharacterSakuya, BgmSakuya));
    g_character_bgms.insert(std::pair<int, unsigned char>(CharacterAlice, BgmAlice));
    g_character_bgms.insert(std::pair<int, unsigned char>(CharacterPatchouli, BgmPatchouli));
    g_character_bgms.insert(std::pair<int, unsigned char>(CharacterYoumu, BgmYoumu));
    g_character_bgms.insert(std::pair<int, unsigned char>(CharacterRemilia, BgmRemilia));
    g_character_bgms.insert(std::pair<int, unsigned char>(CharacterYuyuko, BgmYuyuko));
    g_character_bgms.insert(std::pair<int, unsigned char>(CharacterYukari, BgmYukari));
    g_character_bgms.insert(std::pair<int, unsigned char>(CharacterSuika, BgmSuika));
    g_character_bgms.insert(std::pair<int, unsigned char>(CharacterUdonge, BgmUdonge));
    g_character_bgms.insert(std::pair<int, unsigned char>(CharacterAya, BgmAya));
    g_character_bgms.insert(std::pair<int, unsigned char>(CharacterKomachi, BgmKomachi));
    g_character_bgms.insert(std::pair<int, unsigned char>(CharacterIku, BgmIku));
    g_character_bgms.insert(std::pair<int, unsigned char>(CharacterTenshi, BgmTenshi));

    g_weather_banner_effects.insert(std::pair<int, int>(WEATHER_SUNNY, 100));
    g_weather_banner_effects.insert(std::pair<int, int>(WEATHER_DRIZZLE, 110));
    g_weather_banner_effects.insert(std::pair<int, int>(WEATHER_CLOUDY, 120));
    g_weather_banner_effects.insert(std::pair<int, int>(WEATHER_BLUE_SKY, 130));
    g_weather_banner_effects.insert(std::pair<int, int>(WEATHER_HAIL, 140));
    g_weather_banner_effects.insert(std::pair<int, int>(WEATHER_SPRING_HAZE, 150));
    g_weather_banner_effects.insert(std::pair<int, int>(WEATHER_HEAVY_FOG, 160));
    g_weather_banner_effects.insert(std::pair<int, int>(WEATHER_SNOW, 170));
    g_weather_banner_effects.insert(std::pair<int, int>(WEATHER_SUNSHOWER, 180));
    g_weather_banner_effects.insert(std::pair<int, int>(WEATHER_SPRINKLE, 190));
    g_weather_banner_effects.insert(std::pair<int, int>(WEATHER_FIRST_HIT_BOOST, 200));
    g_weather_banner_effects.insert(std::pair<int, int>(WEATHER_WIND_AND_RAIN, 210));
    g_weather_banner_effects.insert(std::pair<int, int>(WEATHER_MOUNTAIN_VAPOR, 220));
    g_weather_banner_effects.insert(std::pair<int, int>(WEATHER_RIVER_MIST, 230));
    g_weather_banner_effects.insert(std::pair<int, int>(WEATHER_TYPHOON, 240));
    g_weather_banner_effects.insert(std::pair<int, int>(WEATHER_RANDOM, 250));
    g_weather_banner_effects.insert(std::pair<int, int>(WEATHER_TENSHI_FINALE, 260));
    g_weather_banner_effects.insert(std::pair<int, int>(WEATHER_NONE, 270));

    g_frame_input_state.reset_input_state_table();
    g_frame_input_state.add_tracked_key(ScanEscape);
    g_frame_input_state.add_tracked_key(ScanF1);
    g_frame_input_state.add_tracked_key(ScanF2);
    g_frame_input_state.add_tracked_key(ScanF3);
    g_frame_input_state.add_tracked_key(ScanF4);
    g_frame_input_state.add_tracked_key(ScanF5);
    g_frame_input_state.add_tracked_key(ScanF6);
    g_frame_input_state.add_tracked_key(ScanF7);
    g_frame_input_state.add_tracked_key(ScanF8);
    g_frame_input_state.add_tracked_key(ScanF9);
    g_frame_input_state.add_tracked_key(ScanF10);
    g_frame_input_state.add_tracked_key(ScanF11);
    g_frame_input_state.add_tracked_key(ScanF12);

    InputBindings bindings;
    std::memset(&bindings, 0, sizeof(bindings));
    bindings.source_id = InputSourceKeyboard;
    bindings.up = 200;
    bindings.down = 208;
    bindings.left = 203;
    bindings.right = 205;
    bindings.buttons[InputButtonA] = 44;
    bindings.buttons[InputButtonB] = 45;
    bindings.buttons[InputButtonC] = 46;
    bindings.buttons[InputButtonD] = 30;
    bindings.buttons[InputButtonAB] = 31;
    bindings.buttons[InputButtonBC] = 32;
    bindings.buttons[InputButtonStart] = 1;
    g_frame_player_input.assign_bindings(&bindings);
    g_combined_menu_input.sources.push_back(&g_frame_player_input);

    std::memset(&bindings, 0, sizeof(bindings));
    bindings.buttons[InputButtonA] = 0;
    bindings.buttons[InputButtonB] = 1;
    bindings.buttons[InputButtonC] = 2;
    bindings.buttons[InputButtonD] = 3;
    bindings.buttons[InputButtonAB] = 4;
    bindings.buttons[InputButtonBC] = 5;
    bindings.buttons[InputButtonStart] = 6;
    g_frame_result_inputs.assign(g_direct_input_backend.gamepad_count, CInputManagerEx());
    for (unsigned index = 0; index < g_frame_result_inputs.size(); ++index) {
        bindings.source_id = index;
        g_frame_result_inputs[index].assign_bindings(&bindings);
        g_combined_menu_input.sources.push_back(&g_frame_result_inputs[index]);
    }

    g_selected_inputs[0] = 0;
    g_selected_input_sources[0] = InputSourceNone;
    g_selected_inputs[1] = 0;
    g_selected_input_sources[1] = InputSourceNone;
    initialize_profile_ui(&g_combined_menu_input);
    initialize_scene_auxiliary();
    initialize_player_profiles_from_game_config();
    g_common_spell_resources.reload_common_resources(255, 96, 96);
    g_score_data.load();
    if (g_game_config.fullscreen)
        SendMessageA(g_main_window, WM_SYSKEYDOWN, VK_RETURN, 0);
    const float volume = g_game_config.volume_bgm * 0.01f * 0.75;
    g_bgm_service.set_master_gain(volume);
    apply_se_percent(g_game_config.volume_se);
}

} // namespace th105
