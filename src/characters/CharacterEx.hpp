#pragma once

#include "Character.hpp"
#include "characters/CpuInputPlan.hpp"

namespace th105 {

// Shared fighter state ends at +0x7A4; roster-specific state follows it.
// Scenario script commands every fighter accepts; other values are the
// character's own handle_character_event codes.
enum ScenarioFighterCommand {
    ScenarioStandAtRightEdge = 100,
    ScenarioReturnFromRight = 150,
    ScenarioHighLeap = 151,
    ScenarioEndPose = 152,
    ScenarioClearWeather = 153,
    ScenarioFadeInBlack = 160,
    ScenarioFadeOutBlack = 161,
    ScenarioFadeInWhite = 162,
    ScenarioFadeOutWhite = 163,
    ScenarioStartSealAura = 170,
    ScenarioStopSealAura = 171,
    ScenarioShowStage5 = 180,
    ScenarioShowStage10 = 181,
    ScenarioShowStage0 = 182,
    ScenarioWaitForDefeatPose = 200,
    ScenarioShowDefeated = 201,
    ScenarioWaitForStand = 202,
};

// Codes every fighter's handler implements with its own positions and weather.
// A "Wait" code holds the script until the command before it has finished.
enum ScenarioStoryCommand {
    StoryCommandOpeningCameraStart = 1,
    StoryCommandOpeningCameraDescend = 2,
    StoryCommandReleaseCamera = 3,
    StoryCommandCenterCamera = 4,
    StoryCommandResetFighter = 5,
    StoryCommandDropIn = 6,
    StoryCommandWaitUntilStanding = 7,
    StoryCommandCarriedAway = 8,
    StoryCommandLeapIn = 9,
    StoryCommandSnapCamera = 11,
    StoryCommandAppear = 50,
    StoryCommandWaitAppear = 51,
    StoryCommandSecondAppear = 101,
    StoryCommandWaitSecondAppear = 102,
    StoryCommandStartSealWeather = 103,
    StoryCommandAppearBehindOpponent = 105,
    StoryCommandWaitAppearBehind = 106,
    StoryCommandLeave = 110,
    StoryCommandWaitLeave = 111,
    StoryCommandSignatureWeather = 113,
    StoryCommandRunOff = 120,
    StoryCommandWaitRunOff = 121
};

class CharacterEx : public Character {
public:
    explicit CharacterEx(const MatchSetup::Side *setup) : Character(setup) {}
    virtual ~CharacterEx();

    virtual void update_shared_state();
    virtual void initialize_battle_state();
    virtual unsigned char handle_system_command(int command);
    virtual unsigned char build_command_flags();
    virtual unsigned char handle_character_event(int event_code) = 0; // +0x60

    // 0x00477830: the shared action entry every fighter's +0x3C falls back to.
    void initialize_common_action_entry();
    // 0x004740C0: the shared per-frame update the fighters' +0x28 calls first.
    void update_common_action_state();
    unsigned char try_ground_border_escape();
    unsigned char try_air_border_escape();
    // Flight (action 214): stores the input direction's angle in work_float_1.
    unsigned char try_start_flight(int window_value, int bypass_window_gate,
                                   int air_movement_limit);

    // Work slots: every action and event handler gives them its own meaning and
    // clears them on entry. They are separate members; an array changes the x87
    // operand order in the action roots. Where one handler uses a slot in a
    // single role, it uses the alias naming that role.
    // unread_*: written, never read. reset_only_*: read, only ever reset.
    union {
        short work_short_0;
        short camera_y_0;
        short count_0;
        short degrees_0;
        short delay_0;
        short duration_0;
        short flag_0;
        short frame_0;
        short momentum_x_0;
        short opacity_0;
        short origin_x_0;
        short pace_0;
        short phase_0;
        short pillar_0;
        short random_0;
        short recoil_0;
        short recovery_0;
        short relative_x_0;
        short sequence_0;
        short side_0;
        short state_0;
        short timer_0;
        short unread_short_0;
    };
    union {
        short work_short_1;
        short count_1;
        short degrees_1;
        short delay_1;
        short duration_1;
        short flag_1;
        short heading_1;
        short health_1;
        short interval_1;
        short limit_1;
        short momentum_y_1;
        short origin_y_1;
        short pace_1;
        short radius_1;
        short random_1;
        short relative_y_1;
        short shake_1;
        short shots_1;
        short side_1;
        short state_1;
        short timer_1;
        short reset_only_short_1;
    };
    union {
        short work_short_2;
        short count_2;
        short degrees_2;
        short delay_2;
        short fan_2;
        short flag_2;
        short limit_2;
        short random_2;
        short segment_2;
        short shake_2;
        short shots_2;
        short tilt_2;
        short timer_2;
        short turn_2;
    };
    union {
        short work_short_3;
        short count_3;
        short degrees_3;
        short delay_3;
        short flag_3;
        short interval_3;
        short limit_3;
        short phase_3;
        short random_3;
        short state_3;
        short step_3;
    };
    union {
        short work_short_4;
        short card_4;
        short count_4;
        short degrees_4;
        short flag_4;
        short interval_4;
        short level_4;
        short limit_4;
        short reach_4;
        short state_4;
        short step_4;
        short unread_short_4;
    };
    union {
        float work_float_0;
        float aim_0;
        float alpha_0;
        float amplitude_0;
        float anchor_x_0;
        float angle_0;
        float aspect_0;
        float counter_0;
        float damage_0;
        float distance_0;
        float dx_squared_0;
        float ease_0;
        float factor_0;
        float fade_0;
        float growth_0;
        float heading_0;
        float height_0;
        float offset_0;
        float push_0;
        float radius_0;
        float ramp_0;
        float rate_0;
        float roll_0;
        float saved_health_0;
        float saved_x_0;
        float scale_0;
        float speed_0;
        float spin_0;
        float spread_0;
        float steer_0;
        float target_x_0;
        float turn_0;
        float velocity_0;
        float unread_float_0;
        float accel_0;
    };
    union {
        float work_float_1;
        float aim_1;
        float alpha_1;
        float amplitude_1;
        float anchor_x_1;
        float anchor_y_1;
        float angle_1;
        float bend_1;
        float boost_1;
        float counter_1;
        float course_1;
        float distance_1;
        float dy_squared_1;
        float ease_1;
        float growth_1;
        float height_1;
        float offset_1;
        float pulse_1;
        float ramp_1;
        float rate_1;
        float roll_1;
        float saved_health_1;
        float saved_y_1;
        float scale_1;
        float speed_1;
        float spin_1;
        float spread_1;
        float target_x_1;
        float target_y_1;
        float velocity_1;
        float shot_count_1;
        float unread_float_1;
        float accel_1;
    };
    union {
        float work_float_2;
        float aim_2;
        float anchor_x_2;
        float angle_2;
        float counter_2;
        float distance_2;
        float ease_2;
        float factor_2;
        float growth_2;
        float heading_2;
        float offset_2;
        float radius_2;
        float roll_2;
        float scale_2;
        float separation_2;
        float speed_2;
        float spread_2;
        float unread_float_2;
        float spin_2;
    };
    union {
        float work_float_3;
        float anchor_y_3;
        float angle_3;
        float drift_3;
        float heading_3;
        float radius_3;
        float scale_3;
        float spin_3;
        float target_y_3;
        float velocity_3;
        float unread_float_3;
        float accel_3;
    };
    union {
        float work_float_4;
        float radius_4;
        float remaining_4;
        float speed_4;
        float target_x_4;
        float velocity_4;
        float unread_float_4;
        float accel_4;
    };
    // Set on move entry and cleared when the button is released; picks the
    // charged or sustained variant.
    unsigned char button_held;
    unsigned char guard_barrier_spawned;
    unsigned char story_card_crush_pending;
    unsigned char limit_effect_shown;
    // Blue Sky clears these outside skill actions. Each roster policy maps
    // its own motion commands to the five window-override latches.
    unsigned char skill_cancel_blocked_0;
    unsigned char skill_cancel_blocked_1;
    unsigned char skill_cancel_blocked_2;
    unsigned char skill_cancel_blocked_3;
    unsigned char skill_cancel_blocked_4;
    unsigned char seal_aura_active;
    unsigned char opponent_in_spell_action; // Sampled from the opponent's action ID, 600..689.
    int seal_aura_period;
    int seal_aura_duration;
    short cpu_combo_roll;
    short cpu_input_plan; // CpuInputPlan
    short control_delay;
    short control_phase;
    short control_step;
    short control_count;
    short unused_cpu_word;
    unsigned short unused_reset_pair[2];
    short story_pose_exit_requested;
    float motion_x;
    float motion_y;
    float policy_x;
    float policy_y;
    float policy_scale;
    // Battle reset clears both cues together; story actions use individual shorts.
    union {
        unsigned story_effect_cues;
        struct {
            short story_effect_phase_done;
            short story_effect_resume_requested;
        };
    };
    unsigned unused_reset_values[3];
    unsigned short unused_reset_tail;
    unsigned char unused_before_default_center[2];
    short default_center_x;
    short default_center_y;
};

typedef char CharacterExSize[sizeof(CharacterEx) == 0x7a4 ? 1 : -1];
typedef char CharacterExFirstField[offsetof(CharacterEx, work_short_0) == 0x730 ? 1 : -1];
typedef char
    CharacterExSkillCancelOffsets[offsetof(CharacterEx, skill_cancel_blocked_0) == 0x754 &&
                                          offsetof(CharacterEx, skill_cancel_blocked_1) == 0x755 &&
                                          offsetof(CharacterEx, skill_cancel_blocked_2) == 0x756 &&
                                          offsetof(CharacterEx, skill_cancel_blocked_3) == 0x757 &&
                                          offsetof(CharacterEx, skill_cancel_blocked_4) == 0x758
                                      ? 1
                                      : -1];
typedef char CharacterExOpponentSpellActionOffset
    [offsetof(CharacterEx, opponent_in_spell_action) == 0x75a ? 1 : -1];
typedef char CharacterExCpuInputPlanOffset[offsetof(CharacterEx, cpu_input_plan) == 0x766 ? 1 : -1];
typedef char CharacterExMotionOffset[offsetof(CharacterEx, motion_x) == 0x778 ? 1 : -1];
typedef char
    CharacterExStoryCueOffsets[offsetof(CharacterEx, story_effect_cues) == 0x78c &&
                                       offsetof(CharacterEx, story_effect_phase_done) == 0x78c &&
                                       offsetof(CharacterEx, story_effect_resume_requested) == 0x78e
                                   ? 1
                                   : -1];
typedef char CharacterExLastWord[offsetof(CharacterEx, default_center_y) == 0x7a2 ? 1 : -1];

} // namespace th105
