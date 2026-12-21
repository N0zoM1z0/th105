#include "YoumuObjectRecords.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"

using namespace th105;

unsigned char YoumuObject::apply_delayed_owner_pose(unsigned int frames_ago)
{
    const YoumuObjectRecord *pose =
        &owner_character->pose_history.at(frames_ago);
    if (pose->frame != attack_state.collision_frame) {
        render_frame = attack_state.collision_frame = pose->frame;
        apply_current_frame();
    }

    unsigned char const hit_reload = pose->mimic_hit_reload;
    if (hit_reload) {
        attack_state.remaining_hits = hit_reload;
        attack_state.collision_result = 0;
    }

    position_x = pose->position_x;
    position_y = pose->position_y;
    center_x = pose->center_x;
    center_y = pose->center_y;
    scale_x = pose->scale_x;
    scale_y = pose->scale_y;
    rotation_x = pose->rotation_x;
    rotation_y = pose->rotation_y;
    rotation_z = pose->rotation_z;
    facing = pose->facing;
    return hit_reload;
}
