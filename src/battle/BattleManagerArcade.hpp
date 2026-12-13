#pragma once

#include "BattleManagerVirtuals.hpp"
#include <list>

namespace th105 {

// The Arcade constructor at 0x00438D80 constructs this list at +0x5b4.
// Keep the rest of the CBattleManager view partial.
struct ArcadeOpponentProgress {
    std::list<int> opponents_00;
    unsigned int round_0c;
    unsigned char fade_pending_10;
    unsigned char unknown_11[3];
};

typedef char ArcadeOpponentProgress_round_offset[
    offsetof(ArcadeOpponentProgress, round_0c) == 0x0c ? 1 : -1];
typedef char ArcadeOpponentProgress_fade_offset[
    offsetof(ArcadeOpponentProgress, fade_pending_10) == 0x10 ? 1 : -1];
typedef char ArcadeOpponentProgress_extent[
    sizeof(ArcadeOpponentProgress) == 0x14 ? 1 : -1];

struct CBattleManagerArcade : CBattleManager {
    virtual void prepare_battle_setup_472110(MatchSetup *setup);
    virtual void transition_slot_34(int value);
    virtual int run_info_phase_pipeline_472f10();

    void prepare_arcade_transition_473050();
    void finalize_arcade_round_473110();

    ArcadeOpponentProgress &opponent_progress_5b4()
    {
        return *reinterpret_cast<ArcadeOpponentProgress *>(
            reinterpret_cast<unsigned char *>(this) + 0x5b4);
    }

    __forceinline unsigned char &fade_transition_pending_5c4()
    {
        return opponent_progress_5b4().fade_pending_10;
    }
};

} // namespace th105
