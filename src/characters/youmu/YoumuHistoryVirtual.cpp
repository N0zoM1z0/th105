#include <deque>
#include "YoumuObjectRecords.hpp"
#include "characters/RosterFighters.hpp"

using namespace th105;

void Youmu::update_shared_state()
{
    pending_pose.frame = attack_state.collision_frame;
    pending_pose.position_x = position_x;
    pending_pose.position_y = position_y;
    pending_pose.center_x = center_x;
    pending_pose.center_y = center_y;
    pending_pose.scale_x = scale_x;
    pending_pose.scale_y = scale_y;
    pending_pose.rotation_x = rotation_x;
    pending_pose.rotation_y = rotation_y;
    pending_pose.rotation_z = rotation_z;
    pending_pose.facing = static_cast<unsigned char>(facing);
    pose_history.push_front(pending_pose);
    if (pose_history.size() > 60)
        pose_history.pop_back();
    pending_pose.mimic_hit_reload = 0;
    CharacterEx::update_shared_state();
}
