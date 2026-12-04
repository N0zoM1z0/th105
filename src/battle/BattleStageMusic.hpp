#pragma once

namespace th105 {

// The native stage/music entry uses __thiscall but does not read its receiver.
// Keep the receiver passed by each caller; its original nominal type is unknown.
struct BattleAudioSetupView {
    void set_stage_music_433860(int stage, int value);
};

} // namespace th105
