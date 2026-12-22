#include "characters/RosterFighters.hpp"

using namespace th105;

void Reimu::initialize_battle_state()
{
    stage_projection_y_offset = -6.0f;
    knockdown_effect_spawned = 0;
    orb_charge_ticks = 0;
    inner_boundary_min_x = 0.0f;
    orb_charges = 0;
    outer_boundary_min_x = 0.0f;
    orb_charge_locked = 0;
    inner_boundary_max_x = 0.0f;
    outer_boundary_max_x = 0.0f;
    inner_boundary_max_y = 0.0f;
    outer_boundary_max_y = 0.0f;
    inner_boundary_min_y = 0.0f;
    outer_boundary_min_y = 0.0f;
    CharacterEx::initialize_battle_state();
}

void Marisa::initialize_battle_state()
{
    orbit_angle = 0.0f;
    orbit_command = ORBIT_IDLE;
    orbit_angular_step = 0.0f;
    orbit_lifetime_ticks = 0;
    orbit_attack_ticks = 0;
    stage_projection_y_offset = -6.0f;
    CharacterEx::initialize_battle_state();
}

void Sakuya::initialize_battle_state()
{
    CharacterEx::initialize_battle_state();
    stage_projection_y_offset = -6.0f;
    alternating_time_stop_ticks = 0;
    continuous_time_stop_ticks = 0;
}

void Alice::initialize_battle_state()
{
    for (int index = 0; index < 4; ++index) {
        doll_counters[index] = 0;
        placed_doll_x[index] = 0.0f;
        placed_doll_y[index] = 0.0f;
        placed_doll_consumed[index] = 0;
    }
    doll_orbit_phase = 0;
    orbit_doll_command_pending = 0;
    CharacterEx::initialize_battle_state();
}

void Patchouli::initialize_battle_state()
{
    stage_projection_y_offset = -6.0f;
    element_orb_ticks = 0;
    skill_pushback_speed = 0.0f;
    story_target_respawn_ticks = 0;
    story_ring_cooldown_ticks = 0;
    story_lattice_tick = 0;
    unused_reset_word = 0;
    story_lattice_ring = 0;
    linked_shot_redirect_ticks = 0;
    CharacterEx::initialize_battle_state();
    learned_skill_levels[4] = 0;
}

void Youmu::initialize_battle_state()
{
    stage_projection_y_offset = -6.0f;
    pending_pose.frame = 0;
    pending_pose.mimic_hit_reload = 0;
    story_slash_origin_x = 0.0f;
    phantom_spawn_requested = 0;
    story_slash_origin_y = 0.0f;
    phantom_command_status = 0;
    story_slash_angle = 0.0f;
    phantom_command = PHANTOM_NO_COMMAND;
    phantom_follow_opponent_ticks = 0;
    phantom_mimic_ticks = 0;
    mimic_no_card_gain = 0;
    story_slash_line_active = 0;
    CharacterEx::initialize_battle_state();
}

void Yuyuko::initialize_battle_state()
{
    stage_projection_y_offset = -6.0f;
    spiral_wave_ticks = 0;
    unread_spiral_countdown = 0;
    spiral_waves_emitted = 0;
    unused_reset_value = 0;
    CharacterEx::initialize_battle_state();
}

void Suika::initialize_battle_state()
{
    stage_projection_y_offset = -6.0f;
    CharacterEx::initialize_battle_state();
    spirit_drain_ticks = 0;
    giant_form_ticks = 0;
}

void Udonge::initialize_battle_state()
{
    stage_projection_y_offset = -6.0f;
    unused_reset_word = 0;
    opacity = 255;
    opacity_scale = 1.0f;
    self_buff_ticks = 0;
    bullet_shroud_ticks = 0;
    cone_half_angle = 0.0f;
    illusion_shot_ticks = 0;
    self_buff_level = 0.0f;
    CharacterEx::initialize_battle_state();
}

void Komachi::initialize_battle_state()
{
    CharacterEx::initialize_battle_state();
    stage_projection_y_offset = -6.0f;
    unused_reset_word = 0;
    orb_burst_ticks = 0;
}

namespace th105 {

// Remilia and Aya share this body in the target: the linker folded two
// identical overrides, and Aya's slot 17 is bound to this one.

} // namespace th105

void Remilia::initialize_battle_state()
{
    stage_projection_y_offset = -6.0f;
    CharacterEx::initialize_battle_state();
}

void Iku::initialize_battle_state()
{
    story_backdrop_y = 0.0f;
    melee_ward_ticks = 0;
    story_reveal_tint = 0;
    story_storm_tick = 0;
    storm_burst_next_shot = 0;
    storm_burst_tick = 0;
    CharacterEx::initialize_battle_state();
}

void Tenshi::initialize_battle_state()
{
    CharacterEx::initialize_battle_state();
    stage_projection_y_offset = -6.0f;
    terrain_segment_heights[0] = 0.0f;
    terrain_segment_heights[1] = 0.0f;
    terrain_segment_heights[2] = 0.0f;
    terrain_segment_heights[3] = 0.0f;
    terrain_segment_heights[4] = 0.0f;
    terrain_segment_heights[5] = 0.0f;
    terrain_segment_heights[6] = 0.0f;
    terrain_segment_heights[7] = 0.0f;
    for (int index = 0; index < 12; ++index) {
        pillar_x[index] = 0.0f;
        pillar_y[index] = 0.0f;
    }
    next_rain_pillar_slot = 0.0f;
    terrain_backdrop_shift = 0.0f;
    terrain_targets_active = 0;
    finale_intro_state = FINALE_INTRO_NOT_SPAWNED;
    orbiter_window_ticks = 0;
    orbiter_release_command = ORBITER_HOLD;
    held_orbiter_count = 0;
    armor_buff_frames = 0;
    pillar_rain_tick = 0;
}

namespace th105 {

// Pointer-only Yukari slot44 view. The paired portal coordinates are two
// x/y arrays cleared in one loop; its unrolled x87 stores stay grouped ahead
// of the counter stores. No full allocation-size claim.

} // namespace th105

void Yukari::initialize_battle_state()
{
    CharacterEx::initialize_battle_state();
    stage_projection_y_offset = -6.0f;
    for (int orb = 0; orb < 2; ++orb) {
        paired_orb_x[orb] = 0.0f;
        paired_orb_y[orb] = 0.0f;
    }
    paired_orb_count = 0;
    story_ambush_ticks = 0;
    story_ambush_recast_ticks = 0;
    story_edge_barrage_row = 0;
    story_crossfire_cooldown = 0;
    story_edge_barrage_ticks = 0;
    finale_ring_tick = 0;
    recovery_effect_spawned = 0;
    stored_shot_count = 0;
    unread_first_reset_flag = 0;
    unread_second_reset_flag = 0;
}
