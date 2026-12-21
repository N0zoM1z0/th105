#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "battle/WeatherIds.hpp"
#include <cstring>
#include <deque>
#include <map>
#include <string>
#include <vector>
#include "input/MenuInputRuntime.hpp"
#include "config/GameConfig.hpp"
#include "battle/effects/EventEffectRecords.hpp"
#include "battle/BattleBaseEffectLifetime.hpp"
#include "battle/fighter/CharacterPolicyMaps.hpp"
#include "config/ScoreData.hpp"
#include "ui/menu/ConfigAudioHelpers.hpp"
#include "ui/CommonSpellResources.hpp"
#include "ui/profile/ProfileUiInfrastructure.hpp"
#include "audio/BgmService.hpp"

namespace th105 {

// Native startup builds a local 0x34 profile record before copying it into
// the input owner. The defaults are independent DWORD fields in this record.
struct SceneBootstrapBindings {
    signed char source_id;
    int up;
    int down;
    int left;
    int right;
    int button0;
    int button1;
    int button2;
    int button3;
    int button4;
    int button5;
    int button6;
    int button7;
};
typedef char binding_size[sizeof(SceneBootstrapBindings) == sizeof(InputBindings) ? 1 : -1];

extern HWND g_main_window;

void __cdecl initialize_player_profiles_from_game_config();

} // namespace th105

// Keep the deque body visible to VC8's alias analysis, but retain both calls.
template __declspec(noinline) void std::deque<CInputManager *>::push_back(
    CInputManager *const &);

namespace th105 {

void __cdecl initialize_scene_resources()
{
    char names[15][16] = {
        "sfjnv", "nbsjtb", "tblvzb", "bmjdf", "qbudipvmj",
        "zpvnv", "sfnjmjb", "zvzvlp", "zvlbsj", "tvjlb",
        "vepohf", "bzb", "lpnbdij", "jlv", "ufotij"
    };
    for (int character = 0; character < 15; ++character) {
        for (unsigned offset = 0; offset < std::strlen(names[character]); ++offset)
            --names[character][offset];
        g_scenario_event_name_map.insert(
            std::pair<int, std::string>(character, std::string(names[character])));
    }

    g_bootstrap_stages.insert(std::pair<int, unsigned char>(0, 0));
    g_bootstrap_stages.insert(std::pair<int, unsigned char>(1, 11));
    g_bootstrap_stages.insert(std::pair<int, unsigned char>(2, 12));
    g_bootstrap_stages.insert(std::pair<int, unsigned char>(3, 13));
    g_bootstrap_stages.insert(std::pair<int, unsigned char>(4, 14));
    g_bootstrap_stages.insert(std::pair<int, unsigned char>(5, 15));
    g_bootstrap_stages.insert(std::pair<int, unsigned char>(6, 16));
    g_bootstrap_stages.insert(std::pair<int, unsigned char>(7, 17));
    g_bootstrap_stages.insert(std::pair<int, unsigned char>(8, 0));
    g_bootstrap_stages.insert(std::pair<int, unsigned char>(9, 5));
    g_bootstrap_stages.insert(std::pair<int, unsigned char>(10, 18));
    g_bootstrap_stages.insert(std::pair<int, unsigned char>(11, 3));
    g_bootstrap_stages.insert(std::pair<int, unsigned char>(12, 2));
    g_bootstrap_stages.insert(std::pair<int, unsigned char>(13, 4));
    g_bootstrap_stages.insert(std::pair<int, unsigned char>(14, 5));

    g_bootstrap_bgms.insert(std::pair<int, unsigned char>(0, 10));
    g_bootstrap_bgms.insert(std::pair<int, unsigned char>(1, 11));
    g_bootstrap_bgms.insert(std::pair<int, unsigned char>(2, 12));
    g_bootstrap_bgms.insert(std::pair<int, unsigned char>(3, 13));
    g_bootstrap_bgms.insert(std::pair<int, unsigned char>(4, 15));
    g_bootstrap_bgms.insert(std::pair<int, unsigned char>(5, 14));
    g_bootstrap_bgms.insert(std::pair<int, unsigned char>(6, 17));
    g_bootstrap_bgms.insert(std::pair<int, unsigned char>(7, 16));
    g_bootstrap_bgms.insert(std::pair<int, unsigned char>(8, 18));
    g_bootstrap_bgms.insert(std::pair<int, unsigned char>(9, 19));
    g_bootstrap_bgms.insert(std::pair<int, unsigned char>(10, 20));
    g_bootstrap_bgms.insert(std::pair<int, unsigned char>(11, 21));
    g_bootstrap_bgms.insert(std::pair<int, unsigned char>(12, 22));
    g_bootstrap_bgms.insert(std::pair<int, unsigned char>(13, 4));
    g_bootstrap_bgms.insert(std::pair<int, unsigned char>(14, 5));

    g_bootstrap_effect_frames.insert(std::pair<int, int>(WEATHER_SUNNY, 100));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(WEATHER_DRIZZLE, 110));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(WEATHER_CLOUDY, 120));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(WEATHER_BLUE_SKY, 130));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(WEATHER_HAIL, 140));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(WEATHER_SPRING_HAZE, 150));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(WEATHER_HEAVY_FOG, 160));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(WEATHER_SNOW, 170));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(WEATHER_SUNSHOWER, 180));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(WEATHER_SPRINKLE, 190));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(WEATHER_FIRST_HIT_BOOST, 200));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(WEATHER_WIND_AND_RAIN, 210));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(WEATHER_MOUNTAIN_VAPOR, 220));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(WEATHER_RIVER_MIST, 230));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(WEATHER_TYPHOON, 240));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(WEATHER_RANDOM, 250));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(WEATHER_TENSHI_FINALE, 260));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(WEATHER_NONE, 270));

    g_frame_input_state.reset_input_state_table();
    g_frame_input_state.add_tracked_key(1);
    g_frame_input_state.add_tracked_key(59);
    g_frame_input_state.add_tracked_key(60);
    g_frame_input_state.add_tracked_key(61);
    g_frame_input_state.add_tracked_key(62);
    g_frame_input_state.add_tracked_key(63);
    g_frame_input_state.add_tracked_key(64);
    g_frame_input_state.add_tracked_key(65);
    g_frame_input_state.add_tracked_key(66);
    g_frame_input_state.add_tracked_key(67);
    g_frame_input_state.add_tracked_key(68);
    g_frame_input_state.add_tracked_key(87);
    g_frame_input_state.add_tracked_key(88);

    SceneBootstrapBindings bindings;
    std::memset(&bindings, 0, sizeof(bindings));
    bindings.source_id = -1;
    bindings.up = 200;
    bindings.down = 208;
    bindings.left = 203;
    bindings.right = 205;
    bindings.button0 = 44;
    bindings.button1 = 45;
    bindings.button2 = 46;
    bindings.button3 = 30;
    bindings.button4 = 31;
    bindings.button5 = 32;
    bindings.button6 = 1;
    g_frame_player_input.assign_profile(&bindings);
    g_combined_menu_input.sources.push_back(&g_frame_player_input);

    std::memset(&bindings, 0, sizeof(bindings));
    bindings.button0 = 0;
    bindings.button1 = 1;
    bindings.button2 = 2;
    bindings.button3 = 3;
    bindings.button4 = 4;
    bindings.button5 = 5;
    bindings.button6 = 6;
    g_frame_result_inputs.assign(g_direct_input_backend.gamepad_count, CInputManagerEx());
    for (unsigned index = 0; index < g_frame_result_inputs.size(); ++index) {
        bindings.source_id = static_cast<signed char>(index);
        g_frame_result_inputs[index].assign_profile(&bindings);
        g_combined_menu_input.sources.push_back(&g_frame_result_inputs[index]);
    }

    g_selected_inputs[0] = 0;
    g_selected_input_sources[0] = -2;
    g_selected_inputs[1] = 0;
    g_selected_input_sources[1] = -2;
    initialize_profile_ui(&g_combined_menu_input);
    initialize_scene_auxiliary();
    initialize_player_profiles_from_game_config();
    g_bootstrap_deck_refresh.reload_common_resources(255, 96, 96);
    g_score_data.load_42f6f0();
    if (g_game_config.fullscreen)
        SendMessageA(g_main_window, WM_SYSKEYDOWN, VK_RETURN, 0);
    const float volume = static_cast<float>(
        static_cast<double>(g_game_config.volume_bgm) * 0.01f * 0.75);
    g_bgm_service.set_master_gain(volume);
    apply_se_percent(g_game_config.volume_se);
}

} // namespace th105
