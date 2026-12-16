#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <cstring>
#include <deque>
#include <map>
#include <string>
#include <vector>
#include "input/MenuInputRuntime.hpp"
#include "battle/EventEffectRecords.hpp"
#include "battle/CharacterPolicyMaps.hpp"
#include "config/ScoreDataDefaults.hpp"
#include "ui/ConfigAudioHelpers.hpp"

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

struct SceneBootstrapDeckRefresh {
    unsigned char reload_common_resources(unsigned char red, unsigned char green,
                                           unsigned char blue);
};
extern std::map<int, std::string> g_bootstrap_character_names;
extern SceneBootstrapDeckRefresh g_bootstrap_deck_refresh;
extern ScoreDataDefaultsView g_bootstrap_score;
extern bool g_bootstrap_send_enter;
extern HWND g_main_window;
extern int g_bootstrap_bgm_percent;
extern int g_bootstrap_se_percent;

bool __cdecl initialize_profile_ui(void *input);
void __cdecl initialize_scene_auxiliary_6654a0();
void __cdecl initialize_player_profiles_from_game_config();

} // namespace th105

// Keep the deque body visible to VC8's alias analysis, but retain both calls.
template __declspec(noinline) void std::deque<CInputManager *>::push_back(
    CInputManager *const &);

namespace th105 {

void __cdecl initialize_scene_resources_43e2e0()
{
    char names[15][16] = {
        "sfjnv", "nbsjtb", "tblvzb", "bmjdf", "qbudipvmj",
        "zpvnv", "sfnjmjb", "zvzvlp", "zvlbsj", "tvjlb",
        "vepohf", "bzb", "lpnbdij", "jlv", "ufotij"
    };
    for (int character = 0; character < 15; ++character) {
        for (unsigned offset = 0; offset < std::strlen(names[character]); ++offset)
            --names[character][offset];
        g_bootstrap_character_names.insert(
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

    g_bootstrap_effect_frames.insert(std::pair<int, int>(0, 100));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(1, 110));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(2, 120));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(3, 130));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(4, 140));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(5, 150));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(6, 160));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(7, 170));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(8, 180));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(9, 190));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(17, 200));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(10, 210));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(11, 220));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(12, 230));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(13, 240));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(14, 250));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(15, 260));
    g_bootstrap_effect_frames.insert(std::pair<int, int>(16, 270));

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
    initialize_scene_auxiliary_6654a0();
    initialize_player_profiles_from_game_config();
    g_bootstrap_deck_refresh.reload_common_resources(255, 96, 96);
    g_bootstrap_score.load_42f6f0();
    if (g_bootstrap_send_enter)
        SendMessageA(g_main_window, 0x104, 13, 0);
    const float volume = static_cast<float>(
        static_cast<double>(g_bootstrap_bgm_percent) * 0.01f * 0.75);
    g_bgm_volume_service.set_volume(volume);
    apply_se_percent(g_bootstrap_se_percent);
}

} // namespace th105
