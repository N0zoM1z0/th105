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
    work_flag_0 = 0;
    policy_x = 0.0f;
    cpu_input_plan = CPU_PLAN_UNSELECTED;
    policy_y = 0.0f;
    control_delay = 0;
    policy_scale = 0.0f;
    control_word_0 = 0;
    control_phase = 0;
    control_step = 0;
    control_count = 0;
    control_word_2 = 0;
    word_772 = 0;
    word_774 = 0;
    default_center_x = 0;
    default_center_y = 0;
    skill_and_card_lock_frames = 0;
    weather_seal_time = 0;
    work_flag_1 = 0;
    limit_effect_shown = 0;
    work_flag_2 = 0;
    skill_cancel_blocked_0 = 0;
    skill_cancel_blocked_1 = 0;
    skill_cancel_blocked_2 = 0;
    skill_cancel_blocked_3 = 0;
    skill_cancel_blocked_4 = 0;
    seal_aura_active = 0;
    opponent_in_spell_action = 0;
    flag_776 = 0;
    weather_card_drain_active = 0;
    seal_aura_period = 0;
    seal_aura_duration = 0;
    learned_skill_levels[0] = 0;
    learned_skill_levels[1] = 0;
    learned_skill_levels[2] = 0;
    learned_skill_levels[3] = 0;
    story_effect_cues = 0;
    dword_790 = 0;
    dword_794 = 0;
    dword_798 = 0;
    word_79c = 0;
}

} // namespace th105
