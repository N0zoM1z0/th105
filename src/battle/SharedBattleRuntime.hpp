#pragma once

#include "battle/effects/EffectManager.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include <stddef.h>

namespace th105 {

enum PracticeStance {
    PracticeStanceStand = 0,
    PracticeStanceCrouch = 1,
    PracticeStanceJump = 2,
    PracticeStancePlayerTwo = 3
};

enum PracticeMovement {
    PracticeMoveLeft = 0,
    PracticeMoveCenter = 1,
    PracticeMoveRight = 2,
    PracticeMoveStill = 3
};

enum PracticeGuardPolicy {
    PracticeGuardAuto = 0,
    PracticeGuardOff = 1,
    PracticeGuardStanding = 2,
    PracticeGuardCrouching = 3,
    PracticeGuardAfterHit = 4
};

enum PracticeCounterHitPolicy {
    PracticeCounterHitForced = 0,
    PracticeCounterHitNormal = 1
};

enum PracticeRecovery {
    PracticeRecoveryForward = 0,
    PracticeRecoveryBackward = 1,
    PracticeRecoveryRandom = 2,
    PracticeRecoveryOff = 3
};

// The practice and versus training settings (0x006FA888), allocated by the
// 0x00438F50 bootstrap.
struct PracticeSettings : ::Environment {
    unsigned char unknown_00; // Reset to 1; no confirmed reader.
    // F-key toggles in versus play: refill health and spirit each frame,
    // and keep the chosen weather.
    int versus_refill;
    int weather_locked;
    // Computed by battle policy, not a setting on the menu's Resume row.
    int dummy_guard_enabled;
    union {
        int menu_options[7]; // Weather through Air Recovery, in row order.
        struct {
            int weather_choice; // 0 none, otherwise weather ID + 1.
            int dummy_spirit_fifths;
            int dummy_stance;
            int dummy_movement;
            int guard_policy;
            int counter_hit_policy;
            int air_recovery;
        };
    };
    unsigned char unknown_2c;
    unsigned char unknown_2d;
    unsigned char unknown_2e;

    // 0x00428030
    void reset();
    // 0x00428070: F1–F3 and F5–F7 for refill, hands and weather.
    void handle_function_keys();
    // 0x00428260: apply the practice options to both fighters.
    void apply_to_fighters();
};

typedef char PracticeSettingsSize[sizeof(PracticeSettings) == 0x30 ? 1 : -1];
typedef char PracticeSettingsOptions[
    offsetof(PracticeSettings, dummy_guard_enabled) == 0x0c &&
    offsetof(PracticeSettings, menu_options) == 0x10 &&
    offsetof(PracticeSettings, weather_choice) == 0x10 &&
    offsetof(PracticeSettings, air_recovery) == 0x28 &&
    offsetof(PracticeSettings, unknown_2c) == 0x2c ? 1 : -1];

extern PracticeSettings *g_practice_settings;
extern CEffectManager<EffectObject> *g_battle_effect_pool;
extern std::map<unsigned int, unsigned short> g_info_effect_lookup_map;

void initialize_shared_battle_runtime();
void destroy_shared_battle_runtime();

} // namespace th105
