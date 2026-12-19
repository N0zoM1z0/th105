#pragma once

#include "battle/collision/CollisionList.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include <stddef.h>

namespace th105 {

class Character;
struct MatchSetup;

// The 17-slot base vtable at 0x006C3624 owns these collision lists. Normal,
// Arcade and Story keep the prefix and override different phase slots.
// RTTI places the empty Environment base at +4.
struct CBattleManagerBase : ::Environment {
    CBattleManagerBase();
    virtual ~CBattleManagerBase();
    virtual void prepare_battle_setup(MatchSetup *setup) = 0;
    virtual void slot_08();
    virtual int update_frame() = 0;
    virtual int run_pipeline_and_transition() = 0;
    virtual int run_reset_pipeline() = 0;
    virtual int run_full_pipeline() = 0;
    virtual int run_120_frame_pipeline() = 0;
    virtual int run_180_frame_pipeline() = 0;
    virtual int run_info_phase_pipeline() = 0;
    virtual int constant_one() = 0;
    virtual void on_fighter_defeated(Character *fighter) = 0;
    virtual void advance_round_resolution() = 0;
    virtual void enter_battle_phase(int value) = 0;
    virtual void render_battle();
    virtual void update_presentation();
    virtual void update_battle_input() = 0;

    // 0x0046AE70: bind the two fighters, reset the round and enter phase 0.
    void initialize_fighter_pair();

    unsigned frame_counter;
    int pending;
    Character *fighters[2];
    unsigned char reserved_14[0x18];
    CollisionList group_2c[2];
    CollisionList group_44[2];
    CollisionList group_5c[2];
    unsigned char reserved_74[0x10];
    // What update_frame returns while a menu is up: 0 keep playing, else
    // the scene's exit code.
    int scene_result;
    // Selects the pipeline update_frame runs this frame (0..6).
    int battle_phase;
};

extern CBattleManagerBase *g_scene_renderer;

typedef char BattleManagerBaseSize[sizeof(CBattleManagerBase) == 0x8c ? 1 : -1];
typedef char BattleManagerBaseCollisionOffsets[
    offsetof(CBattleManagerBase, group_2c) == 0x2c &&
    offsetof(CBattleManagerBase, group_44) == 0x44 &&
    offsetof(CBattleManagerBase, group_5c) == 0x5c &&
    offsetof(CBattleManagerBase, battle_phase) == 0x88 ? 1 : -1];

} // namespace th105
