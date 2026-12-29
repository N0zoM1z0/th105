#pragma once

#include "battle/animation/PatResourceContracts.hpp"

namespace th105 {

// One block of an effect sequence, linked in playback order.
struct PatternData {
    PatternData();
    virtual ~PatternData();
    std::vector<FrameData> frames;
    // Nonzero suppresses the frame-wrap signal used for automatic block advance.
    // Frames still wrap, and explicit block selection remains possible.
    unsigned char suppress_wrap_signal;
    PatternData *previous_block;
    PatternData *next_block;
};
typedef char effect_group_size[sizeof(PatternData) == 0x20 ? 1 : -1];

} // namespace th105
