#pragma once

#include <stddef.h>
#include <deque>
#include "battle/animation/PatResourceContracts.hpp"

namespace th105 {

// A fighter pose with a borrowed PAT frame and an optional hit reload for the phantom.
struct YoumuObjectRecord {
    CharacterFrameData *frame;
    float position_x;
    float position_y;
    float center_x;
    float center_y;
    float scale_x;
    float scale_y;
    float rotation_x;
    float rotation_y;
    float rotation_z;
    unsigned char facing;
    unsigned char mimic_hit_reload; // Zero leaves the phantom's hit state unchanged.
};

typedef char CheckYoumuObjectRecordHitReloadOffset[
    offsetof(YoumuObjectRecord, mimic_hit_reload) == 0x29 ? 1 : -1];

} // namespace th105

namespace th105 {
typedef char CheckYoumuRecordSize[sizeof(YoumuObjectRecord) == 0x2c ? 1 : -1];
}
