#include "Collision.hpp"

// TH105 1.06a body-collision phase at 0x0046CCA0. The CBattleManagerBase
// name is an ABI view; original class and TU spelling remain unknown.

namespace th105 {

// Keep the first fighter at each wall latched until that fighter leaves it.
// These are battle fighter-array slots 0/1, or -1 for an unclaimed wall.
signed char g_left_wall_fighter_slot = -1;
signed char g_right_wall_fighter_slot = -1;

void CBattleManagerBase::resolve_fighter_body_collision()
{
    fighters[0]->body_overlap_x = 0.0f;
    fighters[1]->body_overlap_x = 0.0f;

    if (fighters[0]->attack_state.collision_frame->primary_collision_box == 0 ||
        fighters[1]->attack_state.collision_frame->primary_collision_box == 0) {
        return;
    }

    float first_coupled_motion;
    float second_coupled_motion;
    float first_motion;
    float second_motion;
    first_motion =
        fighters[0]->horizontal_movement_scale * fighters[0]->velocity_x;
    second_motion =
        fighters[1]->horizontal_movement_scale * fighters[1]->velocity_x;
    first_coupled_motion =
        (fighters[1]->outgoing_push_x + fighters[0]->velocity_x) *
        fighters[0]->horizontal_movement_scale;
    second_coupled_motion =
        (fighters[0]->outgoing_push_x + fighters[1]->velocity_x) *
        fighters[1]->horizontal_movement_scale;

    // Target +0x08 is a boundary byte until edge resolution finishes, then
    // a float separation. Only the member written in the active phase is read.
    union BoundarySeparationScratch {
        signed char boundary;
        float separation;
    } first_scratch;
    first_scratch.boundary = fighters[0]->classify_fighter_x_boundary();
    signed char second_boundary = fighters[1]->classify_fighter_x_boundary();

    if (g_right_wall_fighter_slot == 0) {
        if (first_scratch.boundary != -1) {
            g_right_wall_fighter_slot = -1;
        }
    } else if (g_right_wall_fighter_slot == 1 && second_boundary != -1) {
        g_right_wall_fighter_slot = -1;
    }

    if (g_left_wall_fighter_slot == 0) {
        if (first_scratch.boundary != 1) {
            g_left_wall_fighter_slot = -1;
        }
    } else if (g_left_wall_fighter_slot == 1 && second_boundary != 1) {
        g_left_wall_fighter_slot = -1;
    }

    WorldAabb first_box;
    WorldAabb second_box;
    if (first_scratch.boundary == -1 && g_right_wall_fighter_slot < 0) {
        g_right_wall_fighter_slot = 0;
    } else if (second_boundary == -1 && g_right_wall_fighter_slot < 0) {
        g_right_wall_fighter_slot = 1;
    }
    if (first_scratch.boundary == 1 && g_left_wall_fighter_slot < 0) {
        g_left_wall_fighter_slot = 0;
    } else if (second_boundary == 1 && g_left_wall_fighter_slot < 0) {
        g_left_wall_fighter_slot = 1;
    }

    transform_local_aabb_to_world(
        fighters[0],
        fighters[0]->attack_state.collision_frame->primary_collision_box,
        &first_box);
    transform_local_aabb_to_world(
        fighters[1],
        fighters[1]->attack_state.collision_frame->primary_collision_box,
        &second_box);
    if (test_and_accumulate_float_aabb_overlap(&first_box, &second_box) == 0) {
        return;
    }
    reset_collision_extents();

    if (first_scratch.boundary == -1 && g_right_wall_fighter_slot == 0) {
        fighters[1]->position_x -= second_box.right - first_box.left - 1.0;
        if (!(first_coupled_motion *
                    static_cast<signed char>(fighters[0]->facing) +
                second_coupled_motion *
                    static_cast<signed char>(fighters[1]->facing) >=
            0.0f)) {
            return;
        }
        if (!(static_cast<signed char>(fighters[1]->facing) *
                second_coupled_motion >= 0.0f)) {
            return;
        }
        fighters[0]->body_overlap_x = -first_coupled_motion;
        fighters[1]->body_overlap_x = -second_coupled_motion;
        return;
    }

    if (second_boundary == -1 && g_right_wall_fighter_slot == 1) {
        fighters[0]->position_x -= first_box.right - second_box.left - 1.0;
        if (!(second_coupled_motion *
                    static_cast<signed char>(fighters[1]->facing) +
                first_coupled_motion *
                    static_cast<signed char>(fighters[0]->facing) >=
            0.0f)) {
            return;
        }
        if (!(static_cast<signed char>(fighters[0]->facing) *
                first_coupled_motion >= 0.0f)) {
            return;
        }
        fighters[0]->body_overlap_x = -first_coupled_motion;
        fighters[1]->body_overlap_x = -second_coupled_motion;
        return;
    }

    if (second_boundary == 1 && g_left_wall_fighter_slot == 1) {
        fighters[0]->position_x += second_box.right - first_box.left - 1.0;
        if (!(second_coupled_motion *
                    static_cast<signed char>(fighters[1]->facing) +
                first_coupled_motion *
                    static_cast<signed char>(fighters[0]->facing) <=
            0.0f)) {
            return;
        }
        if (!(static_cast<signed char>(fighters[0]->facing) *
                first_coupled_motion <= 0.0f)) {
            return;
        }
        fighters[0]->body_overlap_x = -first_coupled_motion;
        fighters[1]->body_overlap_x = -second_coupled_motion;
        return;
    }

    if (first_scratch.boundary == 1 && g_left_wall_fighter_slot == 0) {
        fighters[1]->position_x += first_box.right - second_box.left - 1.0;
        if (!(first_coupled_motion *
                    static_cast<signed char>(fighters[0]->facing) +
                second_coupled_motion *
                    static_cast<signed char>(fighters[1]->facing) <=
            0.0f)) {
            return;
        }
        if (!(static_cast<signed char>(fighters[1]->facing) *
                second_coupled_motion <= 0.0f)) {
            return;
        }
        fighters[0]->body_overlap_x = -first_coupled_motion;
        fighters[1]->body_overlap_x = -second_coupled_motion;
        return;
    }

    // Both ordinary separation paths share one averaged horizontal velocity.
    float average_motion;
    if (!(first_box.left + first_box.right >
            second_box.right + second_box.left) &&
        (first_box.left + first_box.right !=
             second_box.right + second_box.left ||
         !(first_box.top + first_box.bottom <
               second_box.top + second_box.bottom))) {
        first_scratch.separation = first_box.right - second_box.left - 1.0;
        if (first_scratch.separation < 0.0f) {
            first_scratch.separation = 0.0f;
        }
        if (static_cast<char>(
                fighters[0]->test_proposed_x_against_stage_height(
                    -first_scratch.separation * 0.5)) == 0) {
            fighters[0]->position_x -= first_scratch.separation * 0.5;
        }
        if (static_cast<char>(
                fighters[1]->test_proposed_x_against_stage_height(
                    first_scratch.separation * 0.5)) == 0) {
            fighters[1]->position_x += first_scratch.separation * 0.5;
        }

        if (!(second_motion *
                  static_cast<signed char>(fighters[1]->facing) <=
              first_motion *
                  static_cast<signed char>(fighters[0]->facing))) {
            return;
        }
        average_motion =
            (second_coupled_motion *
                 static_cast<signed char>(fighters[1]->facing) +
             first_coupled_motion *
                 static_cast<signed char>(fighters[0]->facing)) * 0.5;
        // Round each directional velocity before subtracting its old motion.
        second_coupled_motion =
            average_motion * static_cast<signed char>(fighters[1]->facing);
        first_coupled_motion =
            static_cast<signed char>(fighters[0]->facing) * average_motion;
        first_motion = first_coupled_motion - first_motion;
        second_motion = second_coupled_motion - second_motion;
        fighters[0]->body_overlap_x = first_motion;
        fighters[1]->body_overlap_x = second_motion;
        return;
    }

    first_scratch.separation = second_box.right - first_box.left - 1.0;
    if (first_scratch.separation < 0.0f) {
        first_scratch.separation = 0.0f;
    }
    const double half_separation = first_scratch.separation * 0.5;
    if (static_cast<char>(
            fighters[0]->test_proposed_x_against_stage_height(half_separation)) == 0) {
        fighters[0]->position_x += half_separation;
    }
    if (static_cast<char>(
            fighters[1]->test_proposed_x_against_stage_height(
                -first_scratch.separation * 0.5)) == 0) {
        fighters[1]->position_x -= half_separation;
    }

    if (!(static_cast<signed char>(fighters[0]->facing) * first_motion <=
          static_cast<signed char>(fighters[1]->facing) * second_motion)) {
        return;
    }
    average_motion =
        (second_coupled_motion *
             static_cast<signed char>(fighters[1]->facing) +
         first_coupled_motion *
             static_cast<signed char>(fighters[0]->facing)) * 0.5;
    second_coupled_motion =
        average_motion * static_cast<signed char>(fighters[1]->facing);
    first_coupled_motion =
        static_cast<signed char>(fighters[0]->facing) * average_motion;
    fighters[0]->body_overlap_x = first_coupled_motion - fighters[0]->velocity_x;
    fighters[1]->body_overlap_x = second_coupled_motion - fighters[1]->velocity_x;
}

} // namespace th105
