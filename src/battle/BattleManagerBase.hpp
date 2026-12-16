#pragma once

#include "CollisionList.hpp"
#include <stddef.h>

namespace th105 {

struct Fighter;
struct MatchSetup;

// The 17-slot base vtable at 0x006C3624 owns these collision lists. Normal,
// Arcade and Story keep the prefix and override different phase slots.
struct CBattleManagerBase {
    CBattleManagerBase();
    virtual ~CBattleManagerBase();
    virtual void prepare_battle_setup_472110(MatchSetup *setup) = 0;
    virtual void slot_08();
    virtual int dispatch_battle_state_frame_472b20() = 0;
    virtual int run_pipeline_and_transition_472d80() = 0;
    virtual int run_reset_pipeline_472dc0() = 0;
    virtual int run_full_pipeline_471630() = 0;
    virtual int run_120_frame_pipeline_472e10() = 0;
    virtual int run_180_frame_pipeline_472ea0() = 0;
    virtual int run_info_phase_pipeline_472f10() = 0;
    virtual int constant_one_471920() = 0;
    virtual void mark_terminal_pending_if_state_not_3_472490(Fighter *fighter) = 0;
    virtual void post_pipeline_slot_30() = 0;
    virtual void transition_slot_34(int value) = 0;
    virtual void render_battle();
    virtual void update_presentation();
    virtual void pre_reset_slot_40() = 0;

    unsigned frame_counter_04;
    int pending_08;
    Fighter *fighter_0c;
    Fighter *fighter_10;
    unsigned char reserved_14[0x18];
    CollisionList group_2c[2];
    CollisionList group_44[2];
    CollisionList group_5c[2];
};

extern CBattleManagerBase *g_scene_renderer;

typedef char BattleManagerBaseSize[sizeof(CBattleManagerBase) == 0x74 ? 1 : -1];
typedef char BattleManagerBaseCollisionOffsets[
    offsetof(CBattleManagerBase, group_2c) == 0x2c &&
    offsetof(CBattleManagerBase, group_44) == 0x44 &&
    offsetof(CBattleManagerBase, group_5c) == 0x5c ? 1 : -1];

} // namespace th105
