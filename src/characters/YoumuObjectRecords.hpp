#pragma once

#include <stddef.h>
#include <deque>

namespace th105 {

struct YoumuObjectRecord {
    unsigned int identifier_00;
    float x_04;
    float y_08;
    float field_0c;
    float field_10;
    float field_14;
    float field_18;
    float field_1c;
    float field_20;
    float field_24;
    unsigned char facing_28;
    unsigned char phase_29;
};

struct YoumuRecordOwner {
    unsigned char unknown_000[0x7d0];
    std::deque<YoumuObjectRecord> records_7d0;
};

struct YoumuObjectRecordState {
    unsigned char unknown_000[0xec];
    float position_x;
    float position_y;
    unsigned char unknown_0f4[0x10];
    unsigned char facing;
    unsigned char unknown_105[0x03];
    float center_x;
    float center_y;
    unsigned char unknown_110[0x0c];
    float scale_x;
    float scale_y;
    float rotation_x;
    float rotation_y;
    float rotation_z;
    unsigned char unknown_130[0x20];
    unsigned int field_150;
    unsigned char unknown_154[0x04];
    unsigned int collision_frame;
    unsigned char unknown_15c[0x24];
    unsigned int collision_result;
    unsigned char remaining_hits;
    unsigned char unknown_185[0x1c3];
    YoumuRecordOwner *owner_character;

    void reset_for_new_record();
    unsigned char apply_owner_record(unsigned int index);
};

typedef char CheckYoumuObjectRecordPhaseOffset[
    offsetof(YoumuObjectRecord, phase_29) == 0x29 ? 1 : -1];
typedef char CheckYoumuObjectRecordIdentifierOffset[
    offsetof(YoumuObjectRecordState, collision_frame) == 0x158 ? 1 : -1];
typedef char CheckYoumuObjectRecordStateOffset[
    offsetof(YoumuObjectRecordState, collision_result) == 0x180 ? 1 : -1];
typedef char CheckYoumuObjectRecordOwnerOffset[
    offsetof(YoumuObjectRecordState, owner_character) == 0x348 ? 1 : -1];

} // namespace th105

namespace th105 {
typedef char CheckYoumuRecordSize[sizeof(YoumuObjectRecord) == 0x2c ? 1 : -1];
typedef char CheckYoumuHistoryOffset[offsetof(YoumuRecordOwner, records_7d0) == 0x7d0 ? 1 : -1];
}
