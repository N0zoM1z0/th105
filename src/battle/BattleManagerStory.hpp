#pragma once

#include "BattleManagerBase.hpp"
#include "battle/collision/Collision.hpp"

namespace th105 {

struct StoryInfoPhaseCounterView {
    unsigned char reserved_000[0x494];
    int counter_494;
};

// The Story table at 0x006C1374 uses the common collision-list prefix. No
// additional nontrivial members are constructed at the two allocation sites.
struct CBattleManagerStory : CBattleManagerBase {
    virtual void prepare_battle_setup(MatchSetup *setup);
    virtual int dispatch_battle_state_frame_472b20();
    virtual int run_pipeline_and_transition();
    virtual int run_reset_pipeline();
    virtual int run_full_pipeline();
    virtual int run_120_frame_pipeline();
    virtual int run_180_frame_pipeline();
    virtual int run_info_phase_pipeline();
    virtual int constant_one();
    virtual void mark_terminal_pending_if_state_not_3_472490(Character *fighter);
    virtual void post_pipeline_slot_30();
    virtual void transition_slot_34(int phase);
    virtual void render_battle();
    virtual void update_presentation();
    virtual void pre_reset_slot_40();

    unsigned char reserved_74[0x10];
    int result_84;
    int phase_88;
    StoryInfoPhaseCounterView *info;
    signed char mode_90;
    unsigned char transition_flag;
    unsigned char reserved_92[2];
    int outcome_band;
    int tally_second;
    int tally_third;
    int phase_a0;
    unsigned char transition;

    void reset_fighter_fields_6b4_728_view();
    void reset_fighter_fields_6bc_728_view();
    void prepare_match_roster();
    void run_global_action_owned_phase_view();
    void resolve_fighter_body_collision();
    void run_global_position_status_timer_phase_view();
    void run_post_update_callbacks_view();
};

typedef char BattleManagerStorySize[sizeof(CBattleManagerStory) == 0xa8 ? 1 : -1];
typedef char BattleManagerStoryOffsets[
    offsetof(CBattleManagerStory, phase_88) == 0x88 &&
    offsetof(CBattleManagerStory, info) == 0x8c &&
    offsetof(CBattleManagerStory, mode_90) == 0x90 &&
    offsetof(CBattleManagerStory, transition) == 0xa4 ? 1 : -1];

} // namespace th105
