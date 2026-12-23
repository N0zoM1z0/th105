#pragma once

// 0x004519E0 orders by unsigned start_ms and keeps equal timestamps.
#include <set>

namespace th105 {
struct SceneInterpolationEntry {
    int object_id;
    unsigned int start_ms;
    unsigned int end_ms;
    union {
        // The script supplies one DWORD; interpolation and commit read it differently.
        unsigned int channel_word;
        float scalar;
        unsigned char channel_low_byte;
    } target;
    int easing;
    int command_id;
};

struct SceneTimelineStartLess {
    bool operator()(const SceneInterpolationEntry &a,
                    const SceneInterpolationEntry &b) const
    {
        return a.start_ms < b.start_ms;
    }
};
typedef std::multiset<SceneInterpolationEntry,SceneTimelineStartLess> SceneTimelineEntries;

typedef char SceneTimelineEntrySize[sizeof(SceneInterpolationEntry)==0x18?1:-1];
}
