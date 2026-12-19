#include "YoumuObjectRecords.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"

using namespace th105;

unsigned char YoumuObject::apply_owner_record(unsigned int index)
{
    YoumuObjectRecord *record =
        &owner_character->records.at(index);
    if (record->frame != attack_state.collision_frame) {
        render_frame = attack_state.collision_frame = record->frame;
        apply_current_frame();
    }

    unsigned char const phase = record->phase;
    if (phase) {
        attack_state.remaining_hits = phase;
        attack_state.collision_result = 0;
    }

    position_x = record->position_x;
    position_y = record->position_y;
    center_x = record->center_x;
    center_y = record->center_y;
    scale_x = record->scale_x;
    scale_y = record->scale_y;
    rotation_x = record->rotation_x;
    rotation_y = record->rotation_y;
    rotation_z = record->rotation_z;
    facing = record->facing;
    return phase;
}
