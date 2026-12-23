#include <stddef.h>
#include "characters/CharacterEx.hpp"
namespace th105 {

void CharacterEx::initialize_battle_state()
{
    Character::initialize_battle_state();
    work_float_0 = 0.0f;
    work_float_1 = 0.0f;
    work_short_0 = 0;
    work_float_2 = 0.0f;
    work_short_1 = 0;
    work_float_3 = 0.0f;
    work_short_2 = 0;
    work_float_4 = 0.0f;
    work_short_3 = 0;
    motion_x = 0.0f;
    work_short_4 = 0;
    motion_y = 0.0f;
    button_held = 0;
    policy_x = 0.0f;
    cpu_input_plan = CPU_PLAN_UNSELECTED;
    policy_y = 0.0f;
    control_delay = 0;
    policy_scale = 0.0f;
    cpu_combo_roll = 0;
    control_phase = 0;
    control_step = 0;
    control_count = 0;
    unused_cpu_word = 0;
    unused_reset_pair[0] = 0;
    unused_reset_pair[1] = 0;
    default_center_x = 0;
    default_center_y = 0;
    skill_and_card_lock_frames = 0;
    weather_seal_time = 0;
    guard_barrier_spawned = 0;
    limit_effect_shown = 0;
    story_card_crush_pending = 0;
    skill_cancel_blocked_0 = 0;
    skill_cancel_blocked_1 = 0;
    skill_cancel_blocked_2 = 0;
    skill_cancel_blocked_3 = 0;
    skill_cancel_blocked_4 = 0;
    seal_aura_active = 0;
    opponent_in_spell_action = 0;
    story_pose_exit_requested = 0;
    weather_card_drain_active = 0;
    seal_aura_period = 0;
    seal_aura_duration = 0;
    learned_skill_levels[0] = 0;
    learned_skill_levels[1] = 0;
    learned_skill_levels[2] = 0;
    learned_skill_levels[3] = 0;
    story_effect_cues = 0;
    unused_reset_values[0] = 0;
    unused_reset_values[1] = 0;
    unused_reset_values[2] = 0;
    unused_reset_tail = 0;
}

} // namespace th105
