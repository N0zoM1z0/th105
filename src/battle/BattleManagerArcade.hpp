#pragma once

#include "BattleManagerVirtuals.hpp"
#include <list>

namespace th105 {

// The Arcade constructor at 0x00438D80 constructs this list at +0x5b4.
struct ArcadeOpponentProgress {
    std::list<int> pending_opponents;
    unsigned int match_number;
    unsigned char opponent_swap_pending;
    unsigned char unknown_11[3];
};

typedef char ArcadeOpponentProgress_match_offset[
    offsetof(ArcadeOpponentProgress, match_number) == 0x0c ? 1 : -1];
typedef char ArcadeOpponentProgress_swap_offset[
    offsetof(ArcadeOpponentProgress, opponent_swap_pending) == 0x10 ? 1 : -1];
typedef char ArcadeOpponentProgress_extent[
    sizeof(ArcadeOpponentProgress) == 0x14 ? 1 : -1];

struct CBattleManagerArcade : CBattleManager {
    CBattleManagerArcade();
    virtual void prepare_battle_setup(MatchSetup *setup);
    virtual int run_info_phase_pipeline();
    virtual void advance_round_resolution();
    virtual void enter_battle_phase(int value);

    ArcadeOpponentProgress arcade_progress;

    void start_next_opponent();
    void preload_next_opponent();
};

typedef char BattleManagerArcadeSize[sizeof(CBattleManagerArcade) == 0x5c8 ? 1 : -1];
typedef char BattleManagerArcadeProgress[offsetof(CBattleManagerArcade, arcade_progress) == 0x5b4 ? 1 : -1];

} // namespace th105
