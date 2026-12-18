#include "YoumuObjectRecords.hpp"

namespace th105 {

unsigned char YoumuObjectRecordState::apply_owner_record(unsigned int index)
{
    YoumuObjectRecord *record =
        &owner_character->records_7d0.at(index);
    if (record->identifier_00 != collision_frame) {
        field_150 = collision_frame = record->identifier_00;
        reset_for_new_record();
    }

    unsigned char const phase = record->phase_29;
    if (phase) {
        remaining_hits = phase;
        collision_result = 0;
    }

    position_x = record->x_04;
    position_y = record->y_08;
    center_x = record->field_0c;
    center_y = record->field_10;
    scale_x = record->field_14;
    scale_y = record->field_18;
    rotation_x = record->field_1c;
    rotation_y = record->field_20;
    rotation_z = record->field_24;
    facing = record->facing_28;
    return phase;
}

} // namespace th105
