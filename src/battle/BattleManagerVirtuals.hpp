#pragma once

#include "BattleManagerBase.hpp"
#include "Collision.hpp"
#include "ScenarioData.hpp"

namespace th105 {

// The Normal manager owns a scenario at +0x8C. Arcade extends this class
// after its +0x5B0 transition byte, without changing the common vtable slots.
struct CBattleManager : CBattleManagerBase {
    CBattleManager();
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
    virtual void transition_slot_34(int value);
    virtual void render_battle();
    virtual void update_presentation();
    virtual void pre_reset_slot_40();

    unsigned char reserved_74[0x10];
    int state_84;
    int phase_88;
    CScenarioData phase_object_8c;
    unsigned char transition_5b0;

    // Current call sites preserve ECX=this for these linked helpers even where
    // the helper body itself does not consume ECX. These are ABI views only;
    // they do not claim separate source ownership for the target callees.
    void run_global_action_owned_phase_view();
    void resolve_fighter_body_collision();
    void run_global_position_status_timer_phase_view();
    void run_attack_projectile_collision_phase();
    void run_transition_phase_5_4724e0();

    __forceinline unsigned char &transition_state_5b0()
    {
        return transition_5b0;
    }
};

typedef char BattleManagerSize[sizeof(CBattleManager) == 0x5b4 ? 1 : -1];
typedef char BattleManagerTransition[offsetof(CBattleManager, transition_5b0) == 0x5b0 ? 1 : -1];
typedef char CBattleManager_phase_offset_must_be_0x88[
    offsetof(CBattleManager, phase_88) == 0x88 ? 1 : -1];
typedef char CBattleManager_phase_object_offset_must_be_0x8c[
    offsetof(CBattleManager, phase_object_8c) == 0x8c ? 1 : -1];

} // namespace th105
