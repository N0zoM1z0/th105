#pragma once

#include "battle/effects/EffectManager.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include <stddef.h>

namespace th105 {

// The practice and versus training settings (0x006FA888), allocated by the
// 0x00438F50 bootstrap. The practice menu edits options[] by index.
struct PracticeSettings : ::Environment {
    unsigned char enabled;
    // F-key toggles in versus play: refill health and spirit each frame,
    // and keep the chosen weather.
    int restore;
    int weather_locked;
    union {
        int options[8];
        struct {
            // Whether the dummy guards; set each frame from guard_policy.
            int guard;
            // 0 none, otherwise weather + 1.
            int weather;
            // The dummy's spirit, in fifths.
            int dummy_spirit;
            // 0 stand, 1 crouch, 2 jump, 3 controlled by player 2.
            int dummy_stance;
            int dummy_movement;
            int guard_policy;
            // 0 makes every first hit a counter hit.
            int counter_hit;
            int recovery;
        };
    };
    unsigned char flag_2c;
    unsigned char unknown_2d;
    unsigned char flag_2e;

    // 0x00428030
    void reset();
    // 0x00428070: the F5-F12 training keys (weather, restore, card cycling).
    void handle_function_keys();
    // 0x00428260: apply the practice options to both fighters.
    void apply_to_fighters();
};

typedef char PracticeSettingsSize[sizeof(PracticeSettings) == 0x30 ? 1 : -1];
typedef char PracticeSettingsOptions[offsetof(PracticeSettings, options) == 0x0c &&
    offsetof(PracticeSettings, recovery) == 0x28 &&
    offsetof(PracticeSettings, flag_2c) == 0x2c ? 1 : -1];

extern PracticeSettings *g_practice_settings;
extern CEffectManager<EffectObject> *g_battle_effect_pool;
extern std::map<unsigned int, unsigned short> g_info_effect_lookup_map;

void initialize_shared_battle_runtime();
void destroy_shared_battle_runtime();

} // namespace th105
