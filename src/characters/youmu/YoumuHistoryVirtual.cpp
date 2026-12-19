#include <deque>
#include "YoumuObjectRecords.hpp"
#include "characters/RosterFighters.hpp"

using namespace th105;

void Youmu::update_shared_state()
{
    record.frame = attack_state.collision_frame;
    record.position_x = position_x;
    record.position_y = position_y;
    record.center_x = center_x;
    record.center_y = center_y;
    record.scale_x = scale_x;
    record.scale_y = scale_y;
    record.rotation_x = rotation_x;
    record.rotation_y = rotation_y;
    record.rotation_z = rotation_z;
    record.facing = static_cast<unsigned char>(facing);
    records.push_front(record);
    if (records.size() > 60)
        records.pop_back();
    record.phase = 0;
    CharacterEx::update_shared_state();
}
