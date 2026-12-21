#pragma once

// Native4519E0 compares unsigned start_ms, retaining equivalent timestamps.
// The old map<int,20-byte-value> view reproduced layout but not ordering.
#include <set>

namespace th105 {
struct SceneInterpolationEntry24 {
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
    bool operator()(const SceneInterpolationEntry24 &a,
                    const SceneInterpolationEntry24 &b) const
    { return a.start_ms < b.start_ms; }
};
typedef std::multiset<SceneInterpolationEntry24,SceneTimelineStartLess> SceneTimelineEntries;

typedef char SceneTimelineEntrySize[sizeof(SceneInterpolationEntry24)==0x18?1:-1];
}
