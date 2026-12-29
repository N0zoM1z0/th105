#pragma once

namespace th105 {

// Internal CPU-policy selectors, not fighter action IDs or command bits.
// The fighter stores the selected plan in a signed short.
enum CpuInputPlan {
    CPU_PLAN_UNSELECTED = 0,
    CPU_PLAN_WALK_RIGHT = 1,
    CPU_PLAN_WALK_LEFT = 2,
    CPU_PLAN_JUMP_FORWARD = 3,
    CPU_PLAN_JUMP_NEUTRAL = 4,
    CPU_PLAN_JUMP_RIGHT = 5,
    CPU_PLAN_HIGH_JUMP_FORWARD = 6,
    CPU_PLAN_HIGH_JUMP_NEUTRAL = 7,
    CPU_PLAN_HIGH_JUMP_BACK = 8,
    CPU_PLAN_DASH_FORWARD = 9,
    CPU_PLAN_DASH_BACK = 10,
    CPU_PLAN_FLY_UP_FORWARD = 11,
    CPU_PLAN_FLY_UP = 12,
    CPU_PLAN_FLY_UP_BACK = 13,
    CPU_PLAN_FLY_FORWARD = 14,
    CPU_PLAN_FLY_BACK = 15,
    CPU_PLAN_FLY_DOWN_FORWARD = 16,
    CPU_PLAN_FLY_DOWN = 17,
    CPU_PLAN_FLY_DOWN_BACK = 18,
    CPU_PLAN_DASH_ATTACK_A = 100,
    CPU_PLAN_DASH_ATTACK_B = 101,
    CPU_PLAN_DASH_ATTACK_C = 102
};

} // namespace th105
