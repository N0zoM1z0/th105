#pragma once

#include "BattleManagerBase.hpp"
#include "Collision.hpp"

namespace th105 {

struct StoryInfoPhaseCounterView {
    unsigned char reserved_000[0x494];
    int counter_494;
};

// The Story table at 0x006C1374 uses the common collision-list prefix. No
// additional nontrivial members are constructed at the two allocation sites.
struct CBattleManagerStory : CBattleManagerBase {
    virtual void prepare_battle_setup_472110(MatchSetup *setup);
    virtual int dispatch_battle_state_frame_472b20();
    virtual int run_pipeline_and_transition_472d80();
    virtual int run_reset_pipeline_472dc0();
    virtual int run_full_pipeline_471630();
    virtual int run_120_frame_pipeline_472e10();
    virtual int run_180_frame_pipeline_472ea0();
    virtual int run_info_phase_pipeline_472f10();
    virtual int constant_one_471920();
    virtual void mark_terminal_pending_if_state_not_3_472490(Fighter *fighter);
    virtual void post_pipeline_slot_30();
    virtual void transition_slot_34(int phase);
    virtual void render_battle();
    virtual void update_presentation();
    virtual void pre_reset_slot_40();

    unsigned char reserved_74[0x10];
    int result_84;
    int phase_88;
    StoryInfoPhaseCounterView *info_8c;
    signed char mode_90;
    unsigned char transition_flag_91;
    unsigned char reserved_92[2];
    int outcome_band_94;
    int tally_second_98;
    int tally_third_9c;
    int phase_a0;
    unsigned char transition_a4;

    void reset_fighter_fields_6b4_728_view();
    void reset_fighter_fields_6bc_728_view();
    void prepare_match_roster_470060();
    void run_global_action_owned_phase_view();
    void run_attack_projectile_collision_phase();
    void resolve_fighter_body_collision();
    void run_global_position_status_timer_phase_view();
    void run_post_update_callbacks_view();
};

typedef char BattleManagerStorySize[sizeof(CBattleManagerStory) == 0xa8 ? 1 : -1];
typedef char BattleManagerStoryOffsets[
    offsetof(CBattleManagerStory, phase_88) == 0x88 &&
    offsetof(CBattleManagerStory, info_8c) == 0x8c &&
    offsetof(CBattleManagerStory, mode_90) == 0x90 &&
    offsetof(CBattleManagerStory, transition_a4) == 0xa4 ? 1 : -1];

} // namespace th105
