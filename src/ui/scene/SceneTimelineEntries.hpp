#pragma once

// Native4519E0 compares unsigned start, retaining equivalent timestamps.
// The old map<int,20-byte-value> view reproduced layout but not ordering.
#include <set>

namespace th105 {
struct SceneInterpolationEntry24 {
    int object_id;
    unsigned int start;
    unsigned int end;
    union {
        unsigned int uint_0c;
        float float_0c;
        unsigned char byte_0c;
    } target;
    int easing;
    int command_id;
};

struct SceneTimelineStartLess {
    bool operator()(const SceneInterpolationEntry24 &a,
                    const SceneInterpolationEntry24 &b) const
    { return a.start < b.start; }
};
typedef std::multiset<SceneInterpolationEntry24,SceneTimelineStartLess> SceneTimelineEntries;

typedef char SceneTimelineEntrySize[sizeof(SceneInterpolationEntry24)==0x18?1:-1];
}
