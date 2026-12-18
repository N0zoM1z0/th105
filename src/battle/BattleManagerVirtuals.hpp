#pragma once

#include "BattleManagerBase.hpp"
#include "battle/collision/Collision.hpp"
#include "battle/scenario/ScenarioData.hpp"

namespace th105 {

// The Normal manager owns a scenario at +0x8C. Arcade extends this class
// after its +0x5B0 transition byte, without changing the common vtable slots.
struct CBattleManager : CBattleManagerBase {
    CBattleManager();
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
    virtual void transition_slot_34(int value);
    virtual void render_battle();
    virtual void update_presentation();
    virtual void pre_reset_slot_40();

    unsigned char reserved_74[0x10];
    int state_84;
    int phase_88;
    CScenarioData phase_object;
    unsigned char transition;

    // Current call sites preserve ECX=this for these linked helpers even where
    // the helper body itself does not consume ECX. These are ABI views only;
    // they do not claim separate source ownership for the target callees.
    void run_global_action_owned_phase_view();
    void resolve_fighter_body_collision();
    void run_global_position_status_timer_phase_view();
    void begin_win_quote();

    __forceinline unsigned char &transition_state_5b0()
    {
        return transition;
    }
};

typedef char BattleManagerSize[sizeof(CBattleManager) == 0x5b4 ? 1 : -1];
typedef char BattleManagerTransition[offsetof(CBattleManager, transition) == 0x5b0 ? 1 : -1];
typedef char CBattleManager_phase_offset_must_be_0x88[
    offsetof(CBattleManager, phase_88) == 0x88 ? 1 : -1];
typedef char CBattleManager_phase_object_offset_must_be_0x8c[
    offsetof(CBattleManager, phase_object) == 0x8c ? 1 : -1];

} // namespace th105
