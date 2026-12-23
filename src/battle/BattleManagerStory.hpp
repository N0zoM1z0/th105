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
    signed char round_transition_code;
    // Remembers a player defeat until the opponent's segment ends.
    unsigned char player_defeated_in_segment;
    int damage_rank_delta;
    int time_rank_delta;
    int spell_rank_delta;
    // Continues left in this story run; setup grants three.
    int remaining_continues;
    // Set once the player has continued.
    unsigned char continued;

    void prepare_match_roster();
    // 0x00471180: restart the round after the player continues.
    void continue_battle();
};

typedef char BattleManagerStorySize[sizeof(CBattleManagerStory) == 0xa8 ? 1 : -1];
typedef char BattleManagerStoryOffsets
    [offsetof(CBattleManagerStory, battle_phase) == 0x88 &&
             offsetof(CBattleManagerStory, info_manager) == 0x8c &&
             offsetof(CBattleManagerStory, round_transition_code) == 0x90 &&
             offsetof(CBattleManagerStory, player_defeated_in_segment) == 0x91 &&
             offsetof(CBattleManagerStory, damage_rank_delta) == 0x94 &&
             offsetof(CBattleManagerStory, time_rank_delta) == 0x98 &&
             offsetof(CBattleManagerStory, spell_rank_delta) == 0x9c &&
             offsetof(CBattleManagerStory, continued) == 0xa4
         ? 1
         : -1];

} // namespace th105
