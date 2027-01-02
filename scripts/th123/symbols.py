"""Addresses in th123.exe (1.10a) of what the added code uses, by plain name.

They were found by matching the functions of the two games. The conventions are
those of the declarations in src/; functions that link-time code generation gave
another one are not in this table.
"""

FUNCTIONS = {
    'absolute_scalar_float': 0x409520,
    'advance_animation': 0x438C60,
    'advance_weather_forecast': 0x483DB0,
    'announce_weather': 0x438930,
    'apply_current_frame': 0x43A250,
    'atan2_degrees': 0x409760,
    'can_afford_hand_card': 0x468E80,
    'cancel_window_of': 0x489610,
    'charge_card_gauge': 0x487870,
    'consume_spirit': 0x47A9E0,
    'count_projectile_graze': 0x48CDE0,
    'count_recoverable_clash': 0x48CE30,
    'emit_effect': 0x438CE0,
    'face_opponent_and_flip_horizontal_velocity': 0x487C20,
    'force_camera_center_y': 0x486FE0,
    'force_center_x': 0x4294D0,
    'force_center_y': 0x4294F0,
    'force_scale': 0x429510,
    'has_crossed_stage_surface_while_descending': 0x48CFC0,
    'initialize_battle_state': 0x46B9A0,
    'initialize_common_action_entry': 0x48B210,
    'is_in_hit_reaction': 0x469EF0,
    'is_y_at_or_below_stage_surface': 0x439850,
    'lookup_orientation_cosine': 0x4096D0,
    'lookup_orientation_cosine_quantized_abs': 0x4095F0,
    'lookup_orientation_ratio_quantized_abs': 0x4096F0,
    'lookup_orientation_sine': 0x4096A0,
    'lookup_orientation_sine_quantized_abs': 0x409580,
    'match_command': 0x46CC90,
    'mt19937_next_u32': 0x4098D0,
    'play_character_sound': 0x464980,
    'play_shared_sound': 0x439490,
    'position_relative_to_owner_offsets': 0x48CF60,
    'release_auxiliary_renderer': 0x558DC0,
    'release_secondary_animation_renderer': 0x4B0F20,
    'replace_secondary_animation': 0x4B0F50,
    'reset_input_snapshot': 0x46CAC0,
    'reset_transform': 0x438BB0,
    'resolve_stage_surface_landing_transition': 0x487CA0,
    'restore_health_to_max': 0x4639F0,
    'rotate_hand': 0x469B60,
    'scatter_if_owner_hit': 0x48CE90,
    'selector_random_range': 0x438C40,
    'selector_random_roll': 0x4099F0,
    'set_attack_bounds': 0x4B0E40,
    'set_secondary_animation_alpha': 0x4B0EF0,
    'set_story_card_banner': 0x468DE0,
    'set_velocity_polar': 0x438C00,
    'set_vertex_color': 0x4339C0,
    'shake_camera': 0x439470,
    'show_spell_background': 0x46B370,
    'snap_to_target': 0x429530,
    'spawn_owned_object_via_manager': 0x46EB30,
    'spawn_parented_related_object': 0x5B8ED0,
    'spawn_unparented_related_object': 0x59B6C0,
    'sqrt_float_value': 0x486FA0,
    'square_float_value': 0x4097A0,
    'stage_surface_height_at_x': 0x4397F0,
    'start': 0x46EC50,
    'start_common_particle': 0x48CB50,
    'start_spell_card': 0x487B60,
    'try_air_border_escape': 0x487AB0,
    'try_air_dash_back': 0x48A470,
    'try_air_dash_forward': 0x48A380,
    'try_directional_high_jump': 0x487E90,
    'try_ground_border_escape': 0x487990,
    'try_ground_dash': 0x48A220,
    'try_high_jump_cancel': 0x489E90,
    'try_high_jump_from_direction': 0x487900,
    'try_start_flight': 0x48A560,
    'try_use_skill_or_system_card': 0x48A700,
    'turn_heading_toward_related': 0x48CCA0,
    'update_common_action_state': 0x483F40,
    'update_ping_pong_motion_and_periodic_spawn': 0x48C980,
    'update_shared_state': 0x487EF0,
    'zero_velocity_acceleration': 0x4636B0,
    'replace_auxiliary_sprite': 0x466670,
    'assign_samples': 0x46D890,
    'allocate': 0x81FBDC,
    'construct_komachi': 0x6580C0,
    'load_fighter_resources': 0x46C0B0,
    'load_default_deck': 0x4356F0,
    'assign_deck': 0x42DBB0,
    'learn_skill_card': 0x489660,
    'weather_after_skill': 0x483CE0,
    'weather_after_card': 0x483D60,
    'spend_hand_card': 0x469C70,
}
GLOBALS = {
    'g_battle_camera': 0x898600,
    'g_game_mode': 0x898690,
    'g_battle_difficulty': 0x8971D4,
}
# The C runtime in th123.exe and a virtual function, by decorated name.
RUNTIME = {
    '??3@YAXPAX@Z': 0x81F6FA,
    '??2@YAPAXI@Z': 0x81FBDC,
    '_memset': 0x8201B0,
    '__CIsqrt': 0x8200F0,
    '__ftol2_sse': 0x820230,
    '__invalid_parameter_noinfo': 0x81FF70,
    '__fltused': 0x9875,  # only its presence matters
    '?update_cpu_action_policy@Komachi@@UAEXXZ': 0x6BACC0,
}
# Functions in vtables that now lead to hook_<name>.
ORIGINALS = {
    'build_command_flags': 0x487020,
    'sakuya_update_action': 0x4E7650,
    'sakuya_finalize_action': 0x4FDFC0,
    'sakuya_initialize_battle_state': 0x4FDF70,
    'sakuya_choose_input_action': 0x4FF570,
    'sakuya_object_update_action': 0x501BE0,
    'sakuya_object_finalize_action': 0x50CF20,
    'patchouli_update_action': 0x541290,
    'patchouli_finalize_action': 0x554CE0,
    'patchouli_initialize_battle_state': 0x554C70,
    'patchouli_choose_input_action': 0x556440,
    'patchouli_object_update_action': 0x558DF0,
    'patchouli_object_finalize_action': 0x5689E0,
    'komachi_object_update_action': 0x65A290,
    'komachi_object_finalize_action': 0x662E20,
    'select_enter': 0x4222C0,
}
# Functions whose first instructions become a jump to hook_<name>: (address, size
# of those instructions). original_<name> is a copy of them that jumps back.
DETOURS = {
    'reset_input_history': (0x46D950, 8),
    'create_fighter': (0x46DA40, 7),
    'character_name': (0x43F3F0, 8),
    'saved_deck': (0x4356A0, 5),
    'record_cards': (0x432580, 7),
    'record_cards_of_loser': (0x432820, 7),
    'update_shared_state': (0x487EF0, 5),
}

KOMACHI_VTABLE = 0x85DFAC
# slot: decorated name of Tomori's function
TOMORI_SLOTS = {
    10: '?update_action@Tomori@@UAEXXZ',
    15: '?finalize_action@Tomori@@UAEXXZ',
    16: '?update_shared_state@Tomori@@UAEXXZ',
    17: '?initialize_battle_state@Tomori@@UAEXXZ',
    20: '?hook_tomori_choose_input_action@@YIXPAVTomori@@@Z',
    22: '?update_cpu_action_policy@Tomori@@UAEXXZ',
    23: '?update_control_mode@Tomori@@UAEXXZ',
    24: '?handle_character_event@Tomori@@UAEEH@Z',
}

# The character select scene keeps pictures in arrays for twenty fighters and the
# random choice. They move behind its end, with room for number 22.
SPRITE = 0x94
NAME_TEXTURES, NAMES = 0x50D0, 0x5130  # by number
CELL_TEXTURES, CELLS = 0x5E80, 0x5EE0  # by place
SELECT_SIZE = 0x6B10
SELECT_ALLOCATIONS = {0x41E53C: 0x50C0, 0x41E621: 0x50C4, 0x41E6CC: 0x50C4}  # push size; call
# address of a 32-bit displacement: (old, new)
SELECT_OFFSETS = {
    0x421220: (0x110C, CELLS),
    0x4212A9: (0x498 + 20 * SPRITE, NAMES + 20 * SPRITE),
    0x4212C8: (0x498, NAMES),
    0x424486: (0x498, NAMES),
    0x424518: (0x110C, CELLS),
    0x42506B: (0x444, NAME_TEXTURES),
    0x425078: (0x498, NAMES),
    0x425082: (0x498, NAMES),
    0x425097: (0x444, NAME_TEXTURES),
    0x4250E5: (0x110C, CELLS),
    0x4250EF: (0x10BC, CELL_TEXTURES),
    0x425270: (0x10BC, CELL_TEXTURES),
    0x425947: (0x444, NAME_TEXTURES),
    0x425967: (0x10BC, CELL_TEXTURES),
    0x425B6F: (0x110C, CELLS),
    0x425B91: (0x498, NAMES),
}
# address: (old, new)
SELECT_CODE = {
    0x424477: ('6a15', '6a17'),  # pictures of names
    0x42450E: ('6a14', '6a15'),  # cells
    0x42594B: ('bb15000000', 'bb17000000'),
    0x42596B: ('bb14000000', 'bb15000000'),
    0x425B66: ('6a14', '6a15'),
    0x425B83: ('6a15', '6a17'),
    # mov eax, 21; both counts = eax -> 22 fighters, 21 stages
    0x4248D1: ('b815000000' '89442420' '89442438', '6a16' '8f442420' '6a15' '8f442438' '90'),
    0x425007: ('7413', '7313'),  # numbers from 20 on are never locked
}
SELECT_TABLE = (0x4248E2, 0x8821C8)
