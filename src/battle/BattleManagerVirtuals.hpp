#pragma once

#include "BattleManagerBase.hpp"
#include "battle/collision/Collision.hpp"
#include "battle/scenario/ScenarioData.hpp"

namespace th105 {

// The Normal manager owns a scenario at +0x8C. Arcade extends this class
// after its +0x5B0 round-intro byte, without changing the common vtable slots.
struct CBattleManager : CBattleManagerBase {
    CBattleManager();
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
    virtual void enter_battle_phase(int value);
    virtual void render_battle();
    virtual void update_presentation();
    virtual void update_battle_input();

    CScenarioData win_quote_scenario;
    unsigned char round_intro_index;

    void begin_win_quote();
};

typedef char BattleManagerSize[sizeof(CBattleManager) == 0x5b4 ? 1 : -1];
typedef char BattleManagerRoundIntro[offsetof(CBattleManager, round_intro_index) == 0x5b0 ? 1 : -1];
typedef char CBattleManager_phase_offset_must_be_0x88[offsetof(CBattleManager, battle_phase) == 0x88
                                                          ? 1
                                                          : -1];
typedef char CBattleManager_phase_object_offset_must_be_0x8c
    [offsetof(CBattleManager, win_quote_scenario) == 0x8c ? 1 : -1];

} // namespace th105
