#pragma once

#include <stddef.h>
#include <deque>
#include "battle/animation/PatResourceContracts.hpp"

namespace th105 {

// One frame of Youmu's afterimage history: the frame drawn and the
struct YoumuObjectRecord {
    PatRecord88 *frame;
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
    unsigned char phase;
};

typedef char CheckYoumuObjectRecordPhaseOffset[
    offsetof(YoumuObjectRecord, phase) == 0x29 ? 1 : -1];

} // namespace th105

namespace th105 {
typedef char CheckYoumuRecordSize[sizeof(YoumuObjectRecord) == 0x2c ? 1 : -1];
}
