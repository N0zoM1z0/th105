#pragma once

#include "BattleManagerBase.hpp"
#include "battle/collision/Collision.hpp"

namespace th105 {

struct CInfoManagerStory;

// The Story table at 0x006C1374 uses the common collision-list prefix. No
// additional nontrivial members are constructed at the two allocation sites.
struct CBattleManagerStory : CBattleManagerBase {
    virtual void prepare_battle_setup(MatchSetup *setup);
    virtual int update_frame();
    virtual int run_pipeline_and_transition();
    virtual int run_reset_pipeline();
    virtual int run_full_pipeline();
    virtual int run_120_frame_pipeline();
    virtual int run_180_frame_pipeline();
    virtual int run_info_phase_pipeline();
    virtual int constant_one();
    virtual void on_fighter_defeated(Character *fighter);
    virtual void advance_round_resolution();
    virtual void enter_battle_phase(int phase);
    virtual void render_battle();
    virtual void update_presentation();
    virtual void update_battle_input();

    CInfoManagerStory *info_manager;
    signed char mode_90;
    unsigned char transition_flag;
    unsigned char reserved_92[2];
    int outcome_band;
    int tally_second;
    int tally_third;
    // Continues left in this story run; setup grants three.
    int remaining_continues;
    // Set once the player has continued.
    unsigned char continued;

    void reset_fighter_fields_6b4_728_view();
    void reset_fighter_fields_6bc_728_view();
    void prepare_match_roster();
    // 0x00471180: restart the round after the player continues.
    void continue_battle();
    void run_global_action_owned_phase_view();
    void resolve_fighter_body_collision();
    void run_global_position_status_timer_phase_view();
    void run_post_update_callbacks_view();
};

typedef char BattleManagerStorySize[sizeof(CBattleManagerStory) == 0xa8 ? 1 : -1];
typedef char BattleManagerStoryOffsets[
    offsetof(CBattleManagerStory, battle_phase) == 0x88 &&
    offsetof(CBattleManagerStory, info_manager) == 0x8c &&
    offsetof(CBattleManagerStory, mode_90) == 0x90 &&
    offsetof(CBattleManagerStory, continued) == 0xa4 ? 1 : -1];

} // namespace th105
