#pragma once

#include "BattleManagerVirtuals.hpp"
#include <list>

namespace th105 {

// The Arcade constructor at 0x00438D80 constructs this list at +0x5b4.
struct ArcadeOpponentProgress {
    std::list<int> opponents_00;
    unsigned int round;
    unsigned char fade_pending;
    unsigned char unknown_11[3];
};

typedef char ArcadeOpponentProgress_round_offset[
    offsetof(ArcadeOpponentProgress, round) == 0x0c ? 1 : -1];
typedef char ArcadeOpponentProgress_fade_offset[
    offsetof(ArcadeOpponentProgress, fade_pending) == 0x10 ? 1 : -1];
typedef char ArcadeOpponentProgress_extent[
    sizeof(ArcadeOpponentProgress) == 0x14 ? 1 : -1];

struct CBattleManagerArcade : CBattleManager {
    CBattleManagerArcade();
    virtual void prepare_battle_setup(MatchSetup *setup);
    virtual int run_info_phase_pipeline();
    virtual void advance_round_resolution();
    virtual void enter_battle_phase(int value);

    ArcadeOpponentProgress progress_5b4;

    void prepare_arcade_transition();
    void finalize_arcade_round();

    ArcadeOpponentProgress &opponent_progress_5b4()
    {
        return progress_5b4;
    }

    __forceinline unsigned char &fade_transition_pending_5c4()
    {
        return opponent_progress_5b4().fade_pending;
    }
};

typedef char BattleManagerArcadeSize[sizeof(CBattleManagerArcade) == 0x5c8 ? 1 : -1];
typedef char BattleManagerArcadeProgress[offsetof(CBattleManagerArcade, progress_5b4) == 0x5b4 ? 1 : -1];

} // namespace th105
