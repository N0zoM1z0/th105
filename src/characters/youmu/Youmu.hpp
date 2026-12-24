#pragma once

#include "characters/CharacterEx.hpp"
#include "characters/youmu/YoumuObjectRecords.hpp"

#include <deque>

// The Youmu fighter (RTTI .?AVYoumu@@); its own state follows CharacterEx at +0x7A4.
class Youmu : public th105::CharacterEx {
public:
    explicit Youmu(const th105::MatchSetup::Side *setup);
    virtual void update_action();
    virtual void finalize_action();
    virtual void initialize_battle_state();
    virtual void choose_input_action();
    virtual void update_cpu_action_policy();
    virtual void update_control_mode();
    virtual unsigned char handle_character_event(int event_code);

    virtual void update_shared_state(); // +0x40 history override, 0x00539B70
    enum PhantomCommand {
        PHANTOM_NO_COMMAND = 0,
        PHANTOM_SPIRAL_SHOT = 1,
        PHANTOM_DASH = 2,
        PHANTOM_DELAYED_SPIRAL_SHOT = 3,
        PHANTOM_DASH_AND_FOLLOW = 4,
        PHANTOM_SHOT_BARRAGE = 5,
        PHANTOM_ANGLE_SWEEP = 6,
        PHANTOM_STORY_CENTER = 10
    };
    enum { PHANTOM_OBJECT = 899 };

    th105::YoumuObjectRecord pending_pose;
    std::deque<th105::YoumuObjectRecord> pose_history; // Newest first, up to 60 poses.
    unsigned char phantom_spawn_requested;
    unsigned char phantom_command_status; // Published by the fighter and phantom.
    short phantom_command;
    short phantom_follow_opponent_ticks;
    short phantom_mimic_ticks;
    short mimic_no_card_gain;
    float story_slash_origin_x;
    float story_slash_origin_y;
    float story_slash_angle;
    unsigned char story_slash_line_active;
    __forceinline void opening_brake(double amount, bool clear_motion);
    __forceinline bool at_sequence_start(short sequence);
};

typedef char YoumuAllocationSize[sizeof(Youmu) == 0x800 ? 1 : -1];

typedef char YoumuPendingPoseOffset[offsetof(Youmu, pending_pose) == 0x7a4 ? 1 : -1];
typedef char YoumuPoseHistoryOffset[offsetof(Youmu, pose_history) == 0x7d0 ? 1 : -1];
typedef char YoumuPhantomLayout[offsetof(Youmu, phantom_spawn_requested) == 0x7e4 &&
                                        offsetof(Youmu, phantom_command_status) == 0x7e5 &&
                                        offsetof(Youmu, phantom_command) == 0x7e6 &&
                                        offsetof(Youmu, phantom_follow_opponent_ticks) == 0x7e8 &&
                                        offsetof(Youmu, phantom_mimic_ticks) == 0x7ea &&
                                        offsetof(Youmu, mimic_no_card_gain) == 0x7ec
                                    ? 1
                                    : -1];
typedef char YoumuStorySlashLayout[offsetof(Youmu, story_slash_origin_x) == 0x7f0 &&
                                           offsetof(Youmu, story_slash_origin_y) == 0x7f4 &&
                                           offsetof(Youmu, story_slash_angle) == 0x7f8 &&
                                           offsetof(Youmu, story_slash_line_active) == 0x7fc
                                       ? 1
                                       : -1];
