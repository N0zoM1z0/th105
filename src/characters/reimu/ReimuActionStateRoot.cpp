#include "ReimuActionStateStaging.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/RosterFighters.hpp"

using namespace th105;

namespace th105 {

// Natural C++ reconstruction of the Reimu Character +0x28 action-state root (0x00478FA0).
// Exact canonical VC8 SP1 replay over the 81,550-byte callable and 82,924-byte switch envelope.
} // namespace th105

__forceinline void Reimu::emit_fighter_effect_byte_direction(
        int code, float x, float y, unsigned char direction, int trailing)
{
        emit_effect(code, x, y, static_cast<int>(direction), trailing);
    }

void Reimu::update_slot_28()
{
// Shared source fragment; include only within the matching staging context.
    register short reimu_frame_85;
    default_center_x = 0;
    reimu_frame_85 = 85;
    default_center_y = static_cast<short>(reimu_frame_85);
    if (current_action > 149 && current_action < 159 && !work_flag_1) {
        work_flag_1 = 1;
        // Each call can change owner state. Preserve the three later action
        // reads and the unsigned direction argument independently of signed X.
        if (current_action > 149 && current_action < 154) {
            const int direction = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(998,
                static_cast<float>(static_cast<signed char>(direction) * 57) + position_x,
                static_cast<float>(position_y + 94.0), direction, 1, 0, 0);
        }
        if (current_action > 153 && current_action < 158) {
            const int direction = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(998,
                static_cast<float>(static_cast<signed char>(direction) * 57) + position_x,
                static_cast<float>(position_y + 60.0), direction, 1, 0, 0);
        }
        if (current_action == 158) {
            const int direction = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(998,
                static_cast<float>(static_cast<signed char>(direction) * 57) + position_x,
                static_cast<float>(position_y + 100.0), direction, 1, 0, 0);
        }
    }
    if (orb_charge_ticks > 0) {
        if (attack_state.health <= 0 || attack_state.opponent->attack_state.health <= 0)
            orb_charge_ticks = 0;
        if (orb_charge_locked == 0 && (attack_state.collision_result == 1 || attack_state.collision_result == 7)) {
            orb_charges = static_cast<short>(orb_charges + 1);
            orb_charge_locked = 1;
        }
        if (orb_charges >= 7 && current_action <= 10) {
            set_action(RELEASE_SEVEN_ORB_SPELL);
            return;
        }
        // Clearing the timer above does not bypass this decrement or the
        // action-669 test: the cleared timer can finish this phase at -1.
        orb_charge_ticks = static_cast<short>(orb_charge_ticks - 1);
    }
    if (attack_state.hit_stop != 0 || attack_state.opponent->time_stop != 0)
        return;

    register int frame_threshold;
    register short frame_one;
    register int landing_sequence;
    unsigned char reimu_directional_result;
    const int selected_action = current_action;
    switch (selected_action) {
    case 0: {
        resolve_stage_surface_landing_transition();
        if (!velocity_x)
            landing_slide = 0;
        if (!landing_slide) {
            zero_velocity_acceleration();
        } else {
            if (velocity_x > 0.0f) {
                velocity_x = static_cast<float>(velocity_x - 0.5);
                if (velocity_x < 0.0f) {
                    zero_velocity_acceleration();
                    landing_slide = 0;
                }
            }
            if (velocity_x < 0.0f) {
                velocity_x = static_cast<float>(velocity_x + 0.5);
                if (velocity_x > 0.0f) {
                    zero_velocity_acceleration();
                    landing_slide = 0;
                }
            }
        }
        break;
    }
        case 1: {
        resolve_stage_surface_landing_transition();
        if (!landing_slide) {
            zero_velocity_acceleration();
        } else {
            if (velocity_x > 0.0f) {
                velocity_x = static_cast<float>(velocity_x - 0.5);
                if (velocity_x < 0.0f) {
                    zero_velocity_acceleration();
                    landing_slide = 0;
                }
            }
            if (velocity_x < 0.0f) {
                velocity_x = static_cast<float>(velocity_x + 0.5);
                if (velocity_x > 0.0f) {
                    zero_velocity_acceleration();
                    landing_slide = 0;
                }
            }
        }
        const unsigned char completed = advance_frame_and_dispatch();
        if (completed && frame_index == 0)
            set_action(2);
        return;
    }
    case 2: {
        resolve_stage_surface_landing_transition();
        if (!landing_slide) {
            zero_velocity_acceleration();
        } else {
            if (velocity_x > 0.0f) {
                velocity_x = static_cast<float>(velocity_x - 0.5);
                if (velocity_x < 0.0f) {
                    zero_velocity_acceleration();
                    landing_slide = 0;
                }
            }
            if (velocity_x < 0.0f) {
                velocity_x = static_cast<float>(velocity_x + 0.5);
                if (velocity_x > 0.0f) {
                    zero_velocity_acceleration();
                    landing_slide = 0;
                }
            }
        }
        break;
    }
        case 3: {
        resolve_stage_surface_landing_transition();
        if (!landing_slide) {
            zero_velocity_acceleration();
        } else {
            if (velocity_x > 0.0f) {
                velocity_x = static_cast<float>(velocity_x - 0.5);
                if (velocity_x < 0.0f) {
                    zero_velocity_acceleration();
                    landing_slide = 0;
                }
            }
            if (velocity_x < 0.0f) {
                velocity_x = static_cast<float>(velocity_x + 0.5);
                if (velocity_x > 0.0f) {
                    zero_velocity_acceleration();
                    landing_slide = 0;
                }
            }
        }
        const unsigned char completed = advance_frame_and_dispatch();
        if (completed && frame_index == 0)
            set_action(0);
        return;
    }
        case 4:
        resolve_stage_surface_landing_transition();
        velocity_x = 4.5f;
        break;
        case 5:
        resolve_stage_surface_landing_transition();
        velocity_x = -4.5f;
        break;
        case 6:
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 0 && !landing_slide)
            zero_velocity_acceleration();
        if (sequence_index > 0) {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(10);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = 0.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.55f;
            landing_slide = 0;
        }
        return;
        case 7:
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 0 && !landing_slide)
            zero_velocity_acceleration();
        if (sequence_index > 0) {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(10);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = 4.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.55f;
            landing_slide = 0;
        }
        return;
        case 8:
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 0 && !landing_slide)
            zero_velocity_acceleration();
        if (sequence_index > 0) {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(10);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = -4.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.55f;
            landing_slide = 0;
        }
        return;
        case 9:
        if (!acceleration_y)
            acceleration_y = 0.6f;
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(10);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        break;
        case 10:
        resolve_stage_surface_landing_transition();
        zero_velocity_acceleration();
        if (advance_frame_and_dispatch()) {
            if (input_vertical == 0)
                set_action(0);
            else
                set_action(2);
        }
        return;

        case 71: {
// Shared source fragment; include only within the matching staging context.
    if (71 == 71 || 71 == 74) {
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1 && knockdown_effect_spawned == 0) {
            knockdown_effect_spawned = 1;
            spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                static_cast<unsigned char>(facing), 1, 0, 0);
        }
    }
    if ((71 == 71 || 71 == 72 || 71 == 74)
            && sequence_index == 1 && velocity_y < 2.0f) {
        next_sequence_block();
        return;
    }

    if (71 == 74) {
        if (classify_fighter_x_boundary() && velocity_x <= -25.0) {
            set_action(76);
            return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -15.0) {
            set_action(78);
            return;
        }
    }
    if ((71 == 76 && sequence_index > 0) || 71 == 77)
        rotation_z = static_cast<float>(rotation_z - 30.0);
    if (71 != 73 && 71 != 75) {
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (71 == 71 && velocity_y > 0.0f)
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
    }

    if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
        if (71 >= 76)
            dispatch_indexed_event_member(22);
        // The target truncates each velocity before its wrapping WORD product.
        work_short_0 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_x)) * 100);
        work_short_1 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_y)) * 100);
        zero_velocity_acceleration();
        position_y = stage_surface_height_at_x(this);
        set_action(97);
        if (71 == 76 || 71 == 77)
            rotation_z = 0.0f;
        publish_battle_layout_scalar(71 == 73 || 71 == 75
            ? 5.0f : 71 == 76 ? 4.0f : 2.0f);
        if (71 == 76 || 71 == 77)
            reset_transform();
        if (71 < 76)
            dispatch_indexed_event_member(22);
        return;
    }

    if (71 == 75) {
        if (classify_fighter_x_boundary() && velocity_x <= -25.0) {
            set_action(76);
            return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -15.0) {
            set_action(78);
            return;
        }
    }
    if (71 == 73 || 71 == 75) {
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            if (knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, 0, 0);
            }
            if (velocity_y) {
                if (!velocity_x) {
                    select_sequence(3);
                    return;
                }
                select_sequence(2);
                return;
            }
        }
        if (71 == 75)
            return;
        work_short_0 = static_cast<short>(work_short_0 - 1);
        if (work_short_0 < 0)
            work_short_0 = 0;
    } else if (71 == 71 && work_short_0 > 0) {
        --work_short_0;
    }
    if (71 == 71 || 71 == 72 || 71 == 73) {
        if (classify_fighter_x_boundary() && velocity_x < 0.0f) {
            velocity_x = static_cast<float>(velocity_x +
                (71 == 73 ? 2.5 : 1.0));
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
            if (hit_by_melee)
                corner_pushback = 71 == 72 ? velocity_x
                    : static_cast<float>(work_short_0 * -2.0);
        }
        if (71 == 73)
            return;
    }

    if (71 == 76 || 71 == 78) {
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            facing = static_cast<signed char>(-facing);
            velocity_x = 71 == 76 ? -3.0f : -5.0f;
            velocity_y = 71 == 76 ? 10.0f : 3.0f;
            acceleration_y = 0.5f;
            if (knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, 0, 0);
            }
        }
        return;
    }
    if (71 == 77 && sequence_time == 0 && frame_timer == 0
            && frame_index == 0 && sequence_index == 1 && knockdown_effect_spawned == 0) {
        knockdown_effect_spawned = 1;
        spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
            static_cast<unsigned char>(facing), 1, 0, 0);
    }
    advance_frame_and_dispatch();
    return;

    }
// Shared source fragment; include only within the matching staging context.
        case 72: {
// Shared source fragment; include only within the matching staging context.
    if (72 == 71 || 72 == 74) {
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1 && knockdown_effect_spawned == 0) {
            knockdown_effect_spawned = 1;
            spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                static_cast<unsigned char>(facing), 1, 0, 0);
        }
    }
    if ((72 == 71 || 72 == 72 || 72 == 74)
            && sequence_index == 1 && velocity_y < 2.0f) {
        next_sequence_block();
        return;
    }

    if (72 == 74) {
        if (classify_fighter_x_boundary() && velocity_x <= -25.0) {
            set_action(76);
            return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -15.0) {
            set_action(78);
            return;
        }
    }
    if ((72 == 76 && sequence_index > 0) || 72 == 77)
        rotation_z = static_cast<float>(rotation_z - 30.0);
    if (72 != 73 && 72 != 75) {
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (72 == 71 && velocity_y > 0.0f)
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
    }

    if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
        if (72 >= 76)
            dispatch_indexed_event_member(22);
        // The target truncates each velocity before its wrapping WORD product.
        work_short_0 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_x)) * 100);
        work_short_1 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_y)) * 100);
        zero_velocity_acceleration();
        position_y = stage_surface_height_at_x(this);
        set_action(97);
        if (72 == 76 || 72 == 77)
            rotation_z = 0.0f;
        publish_battle_layout_scalar(72 == 73 || 72 == 75
            ? 5.0f : 72 == 76 ? 4.0f : 2.0f);
        if (72 == 76 || 72 == 77)
            reset_transform();
        if (72 < 76)
            dispatch_indexed_event_member(22);
        return;
    }

    if (72 == 75) {
        if (classify_fighter_x_boundary() && velocity_x <= -25.0) {
            set_action(76);
            return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -15.0) {
            set_action(78);
            return;
        }
    }
    if (72 == 73 || 72 == 75) {
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            if (knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, 0, 0);
            }
            if (velocity_y) {
                if (!velocity_x) {
                    select_sequence(3);
                    return;
                }
                select_sequence(2);
                return;
            }
        }
        if (72 == 75)
            return;
        work_short_0 = static_cast<short>(work_short_0 - 1);
        if (work_short_0 < 0)
            work_short_0 = 0;
    } else if (72 == 71 && work_short_0 > 0) {
        --work_short_0;
    }
    if (72 == 71 || 72 == 72 || 72 == 73) {
        if (classify_fighter_x_boundary() && velocity_x < 0.0f) {
            velocity_x = static_cast<float>(velocity_x +
                (72 == 73 ? 2.5 : 1.0));
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
            if (hit_by_melee)
                corner_pushback = 72 == 72 ? velocity_x
                    : static_cast<float>(work_short_0 * -2.0);
        }
        if (72 == 73)
            return;
    }

    if (72 == 76 || 72 == 78) {
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            facing = static_cast<signed char>(-facing);
            velocity_x = 72 == 76 ? -3.0f : -5.0f;
            velocity_y = 72 == 76 ? 10.0f : 3.0f;
            acceleration_y = 0.5f;
            if (knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, 0, 0);
            }
        }
        return;
    }
    if (72 == 77 && sequence_time == 0 && frame_timer == 0
            && frame_index == 0 && sequence_index == 1 && knockdown_effect_spawned == 0) {
        knockdown_effect_spawned = 1;
        spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
            static_cast<unsigned char>(facing), 1, 0, 0);
    }
    advance_frame_and_dispatch();
    return;

    }
// Shared source fragment; include only within the matching staging context.
        case 73: {
// Shared source fragment; include only within the matching staging context.
    if (73 == 71 || 73 == 74) {
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1 && knockdown_effect_spawned == 0) {
            knockdown_effect_spawned = 1;
            spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                static_cast<unsigned char>(facing), 1, 0, 0);
        }
    }
    if ((73 == 71 || 73 == 72 || 73 == 74)
            && sequence_index == 1 && velocity_y < 2.0f) {
        next_sequence_block();
        return;
    }

    if (73 == 74) {
        if (classify_fighter_x_boundary() && velocity_x <= -25.0) {
            set_action(76);
            return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -15.0) {
            set_action(78);
            return;
        }
    }
    if ((73 == 76 && sequence_index > 0) || 73 == 77)
        rotation_z = static_cast<float>(rotation_z - 30.0);
    if (73 != 73 && 73 != 75) {
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (73 == 71 && velocity_y > 0.0f)
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
    }

    if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
        if (73 >= 76)
            dispatch_indexed_event_member(22);
        // The target truncates each velocity before its wrapping WORD product.
        work_short_0 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_x)) * 100);
        work_short_1 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_y)) * 100);
        zero_velocity_acceleration();
        position_y = stage_surface_height_at_x(this);
        set_action(97);
        if (73 == 76 || 73 == 77)
            rotation_z = 0.0f;
        publish_battle_layout_scalar(73 == 73 || 73 == 75
            ? 5.0f : 73 == 76 ? 4.0f : 2.0f);
        if (73 == 76 || 73 == 77)
            reset_transform();
        if (73 < 76)
            dispatch_indexed_event_member(22);
        return;
    }

    if (73 == 75) {
        if (classify_fighter_x_boundary() && velocity_x <= -25.0) {
            set_action(76);
            return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -15.0) {
            set_action(78);
            return;
        }
    }
    if (73 == 73 || 73 == 75) {
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            if (knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, 0, 0);
            }
            if (velocity_y) {
                if (!velocity_x) {
                    select_sequence(3);
                    return;
                }
                select_sequence(2);
                return;
            }
        }
        if (73 == 75)
            return;
        work_short_0 = static_cast<short>(work_short_0 - 1);
        if (work_short_0 < 0)
            work_short_0 = 0;
    } else if (73 == 71 && work_short_0 > 0) {
        --work_short_0;
    }
    if (73 == 71 || 73 == 72 || 73 == 73) {
        if (classify_fighter_x_boundary() && velocity_x < 0.0f) {
            velocity_x = static_cast<float>(velocity_x +
                (73 == 73 ? 2.5 : 1.0));
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
            if (hit_by_melee)
                corner_pushback = 73 == 72 ? velocity_x
                    : static_cast<float>(work_short_0 * -2.0);
        }
        if (73 == 73)
            return;
    }

    if (73 == 76 || 73 == 78) {
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            facing = static_cast<signed char>(-facing);
            velocity_x = 73 == 76 ? -3.0f : -5.0f;
            velocity_y = 73 == 76 ? 10.0f : 3.0f;
            acceleration_y = 0.5f;
            if (knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, 0, 0);
            }
        }
        return;
    }
    if (73 == 77 && sequence_time == 0 && frame_timer == 0
            && frame_index == 0 && sequence_index == 1 && knockdown_effect_spawned == 0) {
        knockdown_effect_spawned = 1;
        spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
            static_cast<unsigned char>(facing), 1, 0, 0);
    }
    advance_frame_and_dispatch();
    return;

    }
// Shared source fragment; include only within the matching staging context.
        case 74: {
// Shared source fragment; include only within the matching staging context.
    if (74 == 71 || 74 == 74) {
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1 && knockdown_effect_spawned == 0) {
            knockdown_effect_spawned = 1;
            spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                static_cast<unsigned char>(facing), 1, 0, 0);
        }
    }
    if ((74 == 71 || 74 == 72 || 74 == 74)
            && sequence_index == 1 && velocity_y < 2.0f) {
        next_sequence_block();
        return;
    }

    if (74 == 74) {
        if (classify_fighter_x_boundary() && velocity_x <= -25.0) {
            set_action(76);
            return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -15.0) {
            set_action(78);
            return;
        }
    }
    if ((74 == 76 && sequence_index > 0) || 74 == 77)
        rotation_z = static_cast<float>(rotation_z - 30.0);
    if (74 != 73 && 74 != 75) {
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (74 == 71 && velocity_y > 0.0f)
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
    }

    if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
        if (74 >= 76)
            dispatch_indexed_event_member(22);
        // The target truncates each velocity before its wrapping WORD product.
        work_short_0 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_x)) * 100);
        work_short_1 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_y)) * 100);
        zero_velocity_acceleration();
        position_y = stage_surface_height_at_x(this);
        set_action(97);
        if (74 == 76 || 74 == 77)
            rotation_z = 0.0f;
        publish_battle_layout_scalar(74 == 73 || 74 == 75
            ? 5.0f : 74 == 76 ? 4.0f : 2.0f);
        if (74 == 76 || 74 == 77)
            reset_transform();
        if (74 < 76)
            dispatch_indexed_event_member(22);
        return;
    }

    if (74 == 75) {
        if (classify_fighter_x_boundary() && velocity_x <= -25.0) {
            set_action(76);
            return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -15.0) {
            set_action(78);
            return;
        }
    }
    if (74 == 73 || 74 == 75) {
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            if (knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, 0, 0);
            }
            if (velocity_y) {
                if (!velocity_x) {
                    select_sequence(3);
                    return;
                }
                select_sequence(2);
                return;
            }
        }
        if (74 == 75)
            return;
        work_short_0 = static_cast<short>(work_short_0 - 1);
        if (work_short_0 < 0)
            work_short_0 = 0;
    } else if (74 == 71 && work_short_0 > 0) {
        --work_short_0;
    }
    if (74 == 71 || 74 == 72 || 74 == 73) {
        if (classify_fighter_x_boundary() && velocity_x < 0.0f) {
            velocity_x = static_cast<float>(velocity_x +
                (74 == 73 ? 2.5 : 1.0));
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
            if (hit_by_melee)
                corner_pushback = 74 == 72 ? velocity_x
                    : static_cast<float>(work_short_0 * -2.0);
        }
        if (74 == 73)
            return;
    }

    if (74 == 76 || 74 == 78) {
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            facing = static_cast<signed char>(-facing);
            velocity_x = 74 == 76 ? -3.0f : -5.0f;
            velocity_y = 74 == 76 ? 10.0f : 3.0f;
            acceleration_y = 0.5f;
            if (knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, 0, 0);
            }
        }
        return;
    }
    if (74 == 77 && sequence_time == 0 && frame_timer == 0
            && frame_index == 0 && sequence_index == 1 && knockdown_effect_spawned == 0) {
        knockdown_effect_spawned = 1;
        spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
            static_cast<unsigned char>(facing), 1, 0, 0);
    }
    advance_frame_and_dispatch();
    return;

    }
// Shared source fragment; include only within the matching staging context.
        case 75: {
// Shared source fragment; include only within the matching staging context.
    if (75 == 71 || 75 == 74) {
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1 && knockdown_effect_spawned == 0) {
            knockdown_effect_spawned = 1;
            spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                static_cast<unsigned char>(facing), 1, 0, 0);
        }
    }
    if ((75 == 71 || 75 == 72 || 75 == 74)
            && sequence_index == 1 && velocity_y < 2.0f) {
        next_sequence_block();
        return;
    }

    if (75 == 74) {
        if (classify_fighter_x_boundary() && velocity_x <= -25.0) {
            set_action(76);
            return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -15.0) {
            set_action(78);
            return;
        }
    }
    if ((75 == 76 && sequence_index > 0) || 75 == 77)
        rotation_z = static_cast<float>(rotation_z - 30.0);
    if (75 != 73 && 75 != 75) {
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (75 == 71 && velocity_y > 0.0f)
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
    }

    if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
        if (75 >= 76)
            dispatch_indexed_event_member(22);
        // The target truncates each velocity before its wrapping WORD product.
        work_short_0 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_x)) * 100);
        work_short_1 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_y)) * 100);
        zero_velocity_acceleration();
        position_y = stage_surface_height_at_x(this);
        set_action(97);
        if (75 == 76 || 75 == 77)
            rotation_z = 0.0f;
        publish_battle_layout_scalar(75 == 73 || 75 == 75
            ? 5.0f : 75 == 76 ? 4.0f : 2.0f);
        if (75 == 76 || 75 == 77)
            reset_transform();
        if (75 < 76)
            dispatch_indexed_event_member(22);
        return;
    }

    if (75 == 75) {
        if (classify_fighter_x_boundary() && velocity_x <= -25.0) {
            set_action(76);
            return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -15.0) {
            set_action(78);
            return;
        }
    }
    if (75 == 73 || 75 == 75) {
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            if (knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, 0, 0);
            }
            if (velocity_y) {
                if (!velocity_x) {
                    select_sequence(3);
                    return;
                }
                select_sequence(2);
                return;
            }
        }
        if (75 == 75)
            return;
        work_short_0 = static_cast<short>(work_short_0 - 1);
        if (work_short_0 < 0)
            work_short_0 = 0;
    } else if (75 == 71 && work_short_0 > 0) {
        --work_short_0;
    }
    if (75 == 71 || 75 == 72 || 75 == 73) {
        if (classify_fighter_x_boundary() && velocity_x < 0.0f) {
            velocity_x = static_cast<float>(velocity_x +
                (75 == 73 ? 2.5 : 1.0));
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
            if (hit_by_melee)
                corner_pushback = 75 == 72 ? velocity_x
                    : static_cast<float>(work_short_0 * -2.0);
        }
        if (75 == 73)
            return;
    }

    if (75 == 76 || 75 == 78) {
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            facing = static_cast<signed char>(-facing);
            velocity_x = 75 == 76 ? -3.0f : -5.0f;
            velocity_y = 75 == 76 ? 10.0f : 3.0f;
            acceleration_y = 0.5f;
            if (knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, 0, 0);
            }
        }
        return;
    }
    if (75 == 77 && sequence_time == 0 && frame_timer == 0
            && frame_index == 0 && sequence_index == 1 && knockdown_effect_spawned == 0) {
        knockdown_effect_spawned = 1;
        spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
            static_cast<unsigned char>(facing), 1, 0, 0);
    }
    advance_frame_and_dispatch();
    return;

    }
// Shared source fragment; include only within the matching staging context.
        case 76: {
// Shared source fragment; include only within the matching staging context.
    if (76 == 71 || 76 == 74) {
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1 && knockdown_effect_spawned == 0) {
            knockdown_effect_spawned = 1;
            spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                static_cast<unsigned char>(facing), 1, 0, 0);
        }
    }
    if ((76 == 71 || 76 == 72 || 76 == 74)
            && sequence_index == 1 && velocity_y < 2.0f) {
        next_sequence_block();
        return;
    }

    if (76 == 74) {
        if (classify_fighter_x_boundary() && velocity_x <= -25.0) {
            set_action(76);
            return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -15.0) {
            set_action(78);
            return;
        }
    }
    if ((76 == 76 && sequence_index > 0) || 76 == 77)
        rotation_z = static_cast<float>(rotation_z - 30.0);
    if (76 != 73 && 76 != 75) {
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (76 == 71 && velocity_y > 0.0f)
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
    }

    if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
        if (76 >= 76)
            dispatch_indexed_event_member(22);
        // The target truncates each velocity before its wrapping WORD product.
        work_short_0 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_x)) * 100);
        work_short_1 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_y)) * 100);
        zero_velocity_acceleration();
        position_y = stage_surface_height_at_x(this);
        set_action(97);
        if (76 == 76 || 76 == 77)
            rotation_z = 0.0f;
        publish_battle_layout_scalar(76 == 73 || 76 == 75
            ? 5.0f : 76 == 76 ? 4.0f : 2.0f);
        if (76 == 76 || 76 == 77)
            reset_transform();
        if (76 < 76)
            dispatch_indexed_event_member(22);
        return;
    }

    if (76 == 75) {
        if (classify_fighter_x_boundary() && velocity_x <= -25.0) {
            set_action(76);
            return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -15.0) {
            set_action(78);
            return;
        }
    }
    if (76 == 73 || 76 == 75) {
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            if (knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, 0, 0);
            }
            if (velocity_y) {
                if (!velocity_x) {
                    select_sequence(3);
                    return;
                }
                select_sequence(2);
                return;
            }
        }
        if (76 == 75)
            return;
        work_short_0 = static_cast<short>(work_short_0 - 1);
        if (work_short_0 < 0)
            work_short_0 = 0;
    } else if (76 == 71 && work_short_0 > 0) {
        --work_short_0;
    }
    if (76 == 71 || 76 == 72 || 76 == 73) {
        if (classify_fighter_x_boundary() && velocity_x < 0.0f) {
            velocity_x = static_cast<float>(velocity_x +
                (76 == 73 ? 2.5 : 1.0));
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
            if (hit_by_melee)
                corner_pushback = 76 == 72 ? velocity_x
                    : static_cast<float>(work_short_0 * -2.0);
        }
        if (76 == 73)
            return;
    }

    if (76 == 76 || 76 == 78) {
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            facing = static_cast<signed char>(-facing);
            velocity_x = 76 == 76 ? -3.0f : -5.0f;
            velocity_y = 76 == 76 ? 10.0f : 3.0f;
            acceleration_y = 0.5f;
            if (knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, 0, 0);
            }
        }
        return;
    }
    if (76 == 77 && sequence_time == 0 && frame_timer == 0
            && frame_index == 0 && sequence_index == 1 && knockdown_effect_spawned == 0) {
        knockdown_effect_spawned = 1;
        spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
            static_cast<unsigned char>(facing), 1, 0, 0);
    }
    advance_frame_and_dispatch();
    return;

    }
// Shared source fragment; include only within the matching staging context.
        case 77: {
        rotation_z = static_cast<float>(rotation_z - 30.0);
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            dispatch_indexed_event_member(22);
            // The target truncates each velocity before its wrapping WORD product.
            work_short_0 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_x)) * 100);
            work_short_1 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_y)) * 100);
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(97);
            rotation_z = 0.0f;
            publish_battle_layout_scalar(2.0f);
            reset_transform();
            return;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1 && knockdown_effect_spawned == 0) {
            knockdown_effect_spawned = 1;
            spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                static_cast<unsigned char>(facing), 1, 0, 0);
        }
        advance_frame_and_dispatch();
        return;
        }
// Shared source fragment; include only within the matching staging context.
        case 78: {
// Shared source fragment; include only within the matching staging context.
    if (78 == 71 || 78 == 74) {
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1 && knockdown_effect_spawned == 0) {
            knockdown_effect_spawned = 1;
            spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                static_cast<unsigned char>(facing), 1, 0, 0);
        }
    }
    if ((78 == 71 || 78 == 72 || 78 == 74)
            && sequence_index == 1 && velocity_y < 2.0f) {
        next_sequence_block();
        return;
    }

    if (78 == 74) {
        if (classify_fighter_x_boundary() && velocity_x <= -25.0) {
            set_action(76);
            return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -15.0) {
            set_action(78);
            return;
        }
    }
    if ((78 == 76 && sequence_index > 0) || 78 == 77)
        rotation_z = static_cast<float>(rotation_z - 30.0);
    if (78 != 73 && 78 != 75) {
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (78 == 71 && velocity_y > 0.0f)
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
    }

    if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
        if (78 >= 76)
            dispatch_indexed_event_member(22);
        // The target truncates each velocity before its wrapping WORD product.
        work_short_0 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_x)) * 100);
        work_short_1 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_y)) * 100);
        zero_velocity_acceleration();
        position_y = stage_surface_height_at_x(this);
        set_action(97);
        if (78 == 76 || 78 == 77)
            rotation_z = 0.0f;
        publish_battle_layout_scalar(78 == 73 || 78 == 75
            ? 5.0f : 78 == 76 ? 4.0f : 2.0f);
        if (78 == 76 || 78 == 77)
            reset_transform();
        if (78 < 76)
            dispatch_indexed_event_member(22);
        return;
    }

    if (78 == 75) {
        if (classify_fighter_x_boundary() && velocity_x <= -25.0) {
            set_action(76);
            return;
        }
        if (classify_fighter_x_boundary() && velocity_x <= -15.0) {
            set_action(78);
            return;
        }
    }
    if (78 == 73 || 78 == 75) {
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            if (knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, 0, 0);
            }
            if (velocity_y) {
                if (!velocity_x) {
                    select_sequence(3);
                    return;
                }
                select_sequence(2);
                return;
            }
        }
        if (78 == 75)
            return;
        work_short_0 = static_cast<short>(work_short_0 - 1);
        if (work_short_0 < 0)
            work_short_0 = 0;
    } else if (78 == 71 && work_short_0 > 0) {
        --work_short_0;
    }
    if (78 == 71 || 78 == 72 || 78 == 73) {
        if (classify_fighter_x_boundary() && velocity_x < 0.0f) {
            velocity_x = static_cast<float>(velocity_x +
                (78 == 73 ? 2.5 : 1.0));
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
            if (hit_by_melee)
                corner_pushback = 78 == 72 ? velocity_x
                    : static_cast<float>(work_short_0 * -2.0);
        }
        if (78 == 73)
            return;
    }

    if (78 == 76 || 78 == 78) {
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            facing = static_cast<signed char>(-facing);
            velocity_x = 78 == 76 ? -3.0f : -5.0f;
            velocity_y = 78 == 76 ? 10.0f : 3.0f;
            acceleration_y = 0.5f;
            if (knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, 0, 0);
            }
        }
        return;
    }
    if (78 == 77 && sequence_time == 0 && frame_timer == 0
            && frame_index == 0 && sequence_index == 1 && knockdown_effect_spawned == 0) {
        knockdown_effect_spawned = 1;
        spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
            static_cast<unsigned char>(facing), 1, 0, 0);
    }
    advance_frame_and_dispatch();
    return;

    }
// Shared source fragment; include only within the matching staging context.
        case 88:
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            work_short_0 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_x)) * 100);
            work_short_1 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_y)) * 100);
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(89);
            publish_battle_layout_scalar(5.0f);
            dispatch_indexed_event_member(22);
            return;
        }
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            if (knockdown_effect_spawned == 0) {
                knockdown_effect_spawned = 1;
                spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, 0, 0);
            }
            if (velocity_y) {
                if (!velocity_x) {
                    select_sequence(3);
                    return;
                }
                select_sequence(2);
                return;
            }
        }
        work_short_0 = static_cast<short>(work_short_0 - 1);
        if (work_short_0 < 0)
            work_short_0 = 0;
        if (classify_fighter_x_boundary() && velocity_x < 0.0f) {
            velocity_x = static_cast<float>(velocity_x + 2.5);
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
            if (hit_by_melee)
                corner_pushback = static_cast<float>(work_short_0 * -2.0);
        }
        return;
        case 89:
        if (sequence_index > 0) {
            rotation_z = static_cast<float>(rotation_z - 40.0);
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                work_short_0 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_x)) * 100);
                work_short_1 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_y)) * 100);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                set_action(97);
                rotation_z = 0.0f;
                publish_battle_layout_scalar(2.0f);
                reset_transform();
                dispatch_indexed_event_member(22);
                return;
            }
        }
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = static_cast<float>(work_short_0 * static_cast<double>(0.0025f));
            velocity_y = static_cast<float>(static_cast<float>(-static_cast<int>(work_short_1)) * static_cast<double>(0.0025f));
            acceleration_y = 0.25f;
            default_center_x = 0;
            default_center_y = static_cast<short>(reimu_frame_85);
            center_x = static_cast<float>(default_center_x);
            center_y = static_cast<float>(default_center_y);
        }
        return;
        case 145:
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1 && knockdown_effect_spawned == 0) {
            knockdown_effect_spawned = 1;
            spawn_owned_object_via_manager(KNOCKDOWN_EFFECT, position_x, position_y,
                static_cast<unsigned char>(facing), 1, 0, 0);
        }
        if (sequence_index == 1 && velocity_y < 2.0f) {
            next_sequence_block();
            return;
        }
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (velocity_y > 0.0f)
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            work_short_0 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_x)) * 100);
            work_short_1 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_y)) * 100);
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(97);
            publish_battle_layout_scalar(2.0f);
            dispatch_indexed_event_member(22);
            return;
        }
        if (work_short_0 > 0)
            --work_short_0;
        if (classify_fighter_x_boundary() && velocity_x < 0.0f) {
            velocity_x = static_cast<float>(velocity_x + 1.0);
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
            if (hit_by_melee)
                corner_pushback = static_cast<float>(work_short_0 * -2.0);
        }
        advance_frame_and_dispatch();
        return;
        case 197:
        landing_sequence = 2;
        if (197 == 199 || (sequence_index == 0 && frame_index <= 2)
                || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (197 != 199) {
            if (sequence_index < 2)
                velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(landing_sequence);
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            if (fighter_category == 2) {
                set_action(700);
                melee_invulnerable_time = 3;
                bullet_invulnerable_time = 3;
                return;
            }
            set_action(0);
            if (input_vertical > 0)
                set_action(1);
        }
        if (sequence_index == 2 && frame_index == (197 == 199 ? 2 : 4)
                && frame_timer == 0) {
            if (position_x > attack_state.opponent->position_x)
                facing = -1;
            if (position_x < attack_state.opponent->position_x)
                facing = 1;
        }
        if (197 != 199 && sequence_index == 0
                && frame_index == 3 && frame_timer == 0) {
            velocity_y = 4.5f;
            velocity_x = 197 == 197 ? 12.5f : -12.5f;
            acceleration_y = 0.35f;
        }
        return;
        case 198:
        landing_sequence = 2;
        if (198 == 199 || (sequence_index == 0 && frame_index <= 2)
                || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (198 != 199) {
            if (sequence_index < 2)
                velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(landing_sequence);
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            if (fighter_category == 2) {
                set_action(700);
                melee_invulnerable_time = 3;
                bullet_invulnerable_time = 3;
                return;
            }
            set_action(0);
            if (input_vertical > 0)
                set_action(1);
        }
        if (sequence_index == 2 && frame_index == (198 == 199 ? 2 : 4)
                && frame_timer == 0) {
            if (position_x > attack_state.opponent->position_x)
                facing = -1;
            if (position_x < attack_state.opponent->position_x)
                facing = 1;
        }
        if (198 != 199 && sequence_index == 0
                && frame_index == 3 && frame_timer == 0) {
            velocity_y = 4.5f;
            velocity_x = 198 == 197 ? 12.5f : -12.5f;
            acceleration_y = 0.35f;
        }
        return;
        case 199:
        if (199 == 199 || (sequence_index == 0 && frame_index <= 2)
                || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch()) {
            if (fighter_category == 2) {
                set_action(700);
                melee_invulnerable_time = 3;
                bullet_invulnerable_time = 3;
                return;
            }
            set_action(0);
            if (input_vertical > 0)
                set_action(1);
        }
        if (sequence_index == 2 && frame_index == (199 == 199 ? 2 : 4)
                && frame_timer == 0) {
            if (position_x > attack_state.opponent->position_x)
                facing = -1;
            if (position_x < attack_state.opponent->position_x)
                facing = 1;
        }
        if (199 != 199 && sequence_index == 0
                && frame_index == 3 && frame_timer == 0) {
            velocity_y = 4.5f;
            velocity_x = 199 == 197 ? 12.5f : -12.5f;
            acceleration_y = 0.35f;
        }
        return;
        case 200:
        resolve_stage_surface_landing_transition();
        landing_slide = 1;
        if (velocity_x > 8.0f) {
            velocity_x = static_cast<float>(velocity_x - 0.5);
            if (velocity_x < 8.0f)
                velocity_x = 8.0f;
        }
        advance_frame_and_dispatch();
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0) {
                const double x_base = static_cast<double>(position_x) + 50.0;
                emit_effect(124,
                    static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                    static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                    static_cast<unsigned char>(facing), 1);
            }
            if (input_vertical < 0) {
                if (static_cast<int>(static_cast<unsigned int>(facing)
                        * static_cast<unsigned int>(input_horizontal)) > 0) {
                    set_action(212);
                    return;
                }
                set_action(211);
                return;
            }
            work_short_0 = static_cast<short>(work_short_0 + 1);
            if ((static_cast<int>(static_cast<unsigned int>(facing)
                    * static_cast<unsigned int>(input_horizontal)) <= 0 && work_short_0 > 5)
                    || work_short_0 > 45) {
                set_action(204);
                return;
            }
        }
        if (sequence_index == 0 && frame_index == 3 && frame_timer == 0) {
            velocity_x = 15.5f;
            const float effect_y = static_cast<float>(position_y + 80.0);
            const float effect_x = static_cast<float>(facing * 80 + position_x);
            emit_effect(125, effect_x, effect_y, static_cast<unsigned char>(facing), 1);
            emit_effect(126, position_x, static_cast<float>(position_y + 80.0),
                static_cast<unsigned char>(facing), 1);
            dispatch_indexed_event_member(31);
        }
        return;
        case 201:
        landing_sequence = 3;
        if (sequence_index == 0 || sequence_index == landing_sequence)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 1 || sequence_index == 2)
            velocity_y = static_cast<float>(velocity_y - 0.5);
        if (sequence_index == 3) {
            velocity_x = static_cast<float>(velocity_x + 3.0);
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (!is_at_stage_surface() && sequence_time % 5 == 0) {
            const double x_base = static_cast<double>(position_x) + 50.0;
            emit_effect(124,
                static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                static_cast<unsigned char>(-facing), 1);
        }
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())
                && sequence_index < landing_sequence) {
            velocity_y = 0.0f;
            acceleration_y = 0.0f;
            position_y = stage_surface_height_at_x(this);
            select_sequence(landing_sequence);
            return;
        }
        else {
            if (advance_frame_and_dispatch()) {
                set_action(0);
                velocity_x = 0.0f;
                return;
            }
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 1) {
                velocity_x = -14.0f;
                velocity_y = 4.0f;
                const float effect_y = static_cast<float>(position_y + 80.0);
                emit_fighter_effect_byte_direction(125, position_x, effect_y,
                    static_cast<unsigned char>(-facing), 1);
                emit_fighter_effect_byte_direction(126, position_x, static_cast<float>(position_y + 80.0),
                    static_cast<unsigned char>(-facing), 1);
                dispatch_indexed_event_member(31);
            }
            return;
        }
        case 202:
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(10);
            return;
        }
        if (sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = static_cast<double>(position_x) + 50.0;
            emit_effect(124,
                static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                static_cast<unsigned char>(facing), 1);
        }
        advance_frame_and_dispatch();
        if (sequence_index == 0 && frame_index == 3 && frame_timer == 0) {
            work_short_0 = 0;
            velocity_x = 10.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.45f;
            const float effect_y = static_cast<float>(position_y + 110.0);
            const float effect_x = static_cast<float>(facing * 80 + position_x);
            emit_fighter_effect_byte_direction(125, effect_x, effect_y,
                static_cast<unsigned char>(facing), 1);
            emit_fighter_effect_byte_direction(126, position_x, static_cast<float>(position_y + 110.0),
                static_cast<unsigned char>(facing), 1);
            dispatch_indexed_event_member(31);
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 2)
            face_opponent_and_flip_horizontal_velocity();
        return;
        case 203:
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 0) {
            velocity_x = -10.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.45f;
            const float effect_y = static_cast<float>(position_y + 120.0);
            emit_fighter_effect_byte_direction(125, position_x, effect_y, static_cast<unsigned char>(-facing), 1);
            emit_fighter_effect_byte_direction(126, position_x, static_cast<float>(position_y + 120.0),
                static_cast<unsigned char>(-facing), 1);
            dispatch_indexed_event_member(31);
        }
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(10);
            return;
        }
        if (sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = static_cast<double>(position_x) + 50.0;
            emit_effect(124,
                static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                static_cast<unsigned char>(-facing), 1);
        }
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 2)
            face_opponent_and_flip_horizontal_velocity();
        return;
        case 204:
        resolve_stage_surface_landing_transition();
        velocity_x = static_cast<float>(velocity_x - 0.75);
        if (velocity_x < 0.0f) {
            velocity_x = 0.0f;
            landing_slide = 0;
        }
        if (advance_frame_and_dispatch()) {
            set_action(0);
            landing_slide = 0;
        }
        return;

// Shared source fragment; include only within the matching staging context.
        case 208:
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(10);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (is_at_stage_surface() || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (208 != 209 && 208 != 210 && 208 != 212
                && sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = static_cast<double>(position_x) + 50.0;
            emit_effect(123,
                static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                static_cast<unsigned char>(facing), 1);
        }
        if (208 != 211 && 208 != 212
                && sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = 208 == 208 || 208 == 220 ? 0.0f
                : 208 == 209 || 208 == 221 ? 8.0f
                : 208 == 210 || 208 == 222 ? -8.0f
                : 208 == 211 ? 3.0f : 9.0f;
            velocity_y = 208 == 208 || 208 == 220 ? 20.0f
                : 208 == 211 || 208 == 212 ? 15.0f : 17.5f;
            acceleration_y = 0.65f;
            landing_slide = 0;
            emit_effect(63, position_x, position_y, static_cast<unsigned char>(facing), 1);
        }
        return;
        case 209:
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(10);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (is_at_stage_surface() || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (209 != 209 && 209 != 210 && 209 != 212
                && sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = static_cast<double>(position_x) + 50.0;
            const unsigned char direction = static_cast<unsigned char>(facing);
            emit_effect(123,
                static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                direction, 1);
        }
        if (209 != 211 && 209 != 212
                && sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = 209 == 208 || 209 == 220 ? 0.0f
                : 209 == 209 || 209 == 221 ? 8.0f
                : 209 == 210 || 209 == 222 ? -8.0f
                : 209 == 211 ? 3.0f : 9.0f;
            velocity_y = 209 == 208 || 209 == 220 ? 20.0f
                : 209 == 211 || 209 == 212 ? 15.0f : 17.5f;
            acceleration_y = 0.65f;
            landing_slide = 0;
            emit_effect(63, position_x, position_y, static_cast<unsigned char>(facing), 1);
        }
        return;
        case 210:
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(10);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (is_at_stage_surface() || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (210 != 209 && 210 != 210 && 210 != 212
                && sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = static_cast<double>(position_x) + 50.0;
            const unsigned char direction = static_cast<unsigned char>(facing);
            emit_effect(123,
                static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                direction, 1);
        }
        if (210 != 211 && 210 != 212
                && sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = 210 == 208 || 210 == 220 ? 0.0f
                : 210 == 209 || 210 == 221 ? 8.0f
                : 210 == 210 || 210 == 222 ? -8.0f
                : 210 == 211 ? 3.0f : 9.0f;
            velocity_y = 210 == 208 || 210 == 220 ? 20.0f
                : 210 == 211 || 210 == 212 ? 15.0f : 17.5f;
            acceleration_y = 0.65f;
            landing_slide = 0;
            emit_effect(63, position_x, position_y, static_cast<unsigned char>(facing), 1);
        }
        return;
        case 211:
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(10);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (is_at_stage_surface() || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (211 != 209 && 211 != 210 && 211 != 212
                && sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = static_cast<double>(position_x) + 50.0;
            emit_effect(123,
                static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                static_cast<unsigned char>(facing), 1);
        }
        if (211 != 211 && 211 != 212
                && sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = 211 == 208 || 211 == 220 ? 0.0f
                : 211 == 209 || 211 == 221 ? 8.0f
                : 211 == 210 || 211 == 222 ? -8.0f
                : 211 == 211 ? 3.0f : 9.0f;
            velocity_y = 211 == 208 || 211 == 220 ? 20.0f
                : 211 == 211 || 211 == 212 ? 15.0f : 17.5f;
            acceleration_y = 0.65f;
            landing_slide = 0;
            emit_effect(63, position_x, position_y, static_cast<unsigned char>(facing), 1);
        }
        return;
        case 212:
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(10);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (is_at_stage_surface() || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (212 != 209 && 212 != 210 && 212 != 212
                && sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = static_cast<double>(position_x) + 50.0;
            const unsigned char direction = static_cast<unsigned char>(facing);
            emit_effect(123,
                static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                direction, 1);
        }
        if (212 != 211 && 212 != 212
                && sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = 212 == 208 || 212 == 220 ? 0.0f
                : 212 == 209 || 212 == 221 ? 8.0f
                : 212 == 210 || 212 == 222 ? -8.0f
                : 212 == 211 ? 3.0f : 9.0f;
            velocity_y = 212 == 208 || 212 == 220 ? 20.0f
                : 212 == 211 || 212 == 212 ? 15.0f : 17.5f;
            acceleration_y = 0.65f;
            landing_slide = 0;
            emit_effect(63, position_x, position_y, static_cast<unsigned char>(facing), 1);
        }
        return;
        case 214: {
        if (advance_frame_and_dispatch()) {
            set_action(9);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0) {
            if (sequence_index == 1)
                dispatch_indexed_event_member(31);
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 6) {
            set_action(9);
            return;
        }
        if (input_vertical > 0) {
            if (input_horizontal * facing > 0)
                work_short_1 = -45;
            else if (input_horizontal * facing < 0)
                work_short_1 = -135;
            else
                work_short_1 = -90;
        } else if (input_vertical < 0) {
            if (input_horizontal * facing > 0)
                work_short_1 = 45;
            else if (input_horizontal * facing < 0)
                work_short_1 = 135;
            else
                work_short_1 = 90;
        } else {
            if (input_horizontal * facing > 0)
                work_short_1 = 0;
            else if (input_horizontal * facing < 0)
                work_short_1 = 180;
        }
        if (sequence_index == 5 || sequence_index == 6)
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (sequence_index > 0 && sequence_index < 5) {
            work_short_3 = static_cast<short>(work_short_3 + 1);
            work_short_2 = static_cast<short>(work_short_1 - static_cast<short>(static_cast<int>(work_float_1)));
            if (work_short_2 > 180)
                work_short_2 = static_cast<short>(work_short_2 - 360);
            if (work_short_2 < -180)
                work_short_2 = static_cast<short>(work_short_2 + 360);
            if (work_short_2 > 0) {
                if (weather == WEATHER_SUNNY)
                    work_float_1 = static_cast<float>(work_float_1 + 3.0);
                else
                    work_float_1 = static_cast<float>(work_float_1 + 1.0);
            }
            if (work_short_2 < 0) {
                if (weather == WEATHER_SUNNY)
                    work_float_1 = static_cast<float>(work_float_1 - 3.0);
                else
                    work_float_1 = static_cast<float>(work_float_1 - 1.0);
            }
            velocity_x = static_cast<float>(lookup_orientation_cosine_quantized_abs(work_float_1) * work_float_0);
            velocity_y = static_cast<float>(lookup_orientation_sine_quantized_abs(work_float_1) * work_float_0);
            if (position_y > 680.0f && velocity_y > 0.0f)
                velocity_y = 0.0f;
            work_float_0 = static_cast<float>(work_float_0 + static_cast<double>(0.3f));
            if (work_float_0 > 10.0f)
                work_float_0 = 10.0f;
            if (weather == WEATHER_SUNNY)
                consume_spirit(5, 1);
            else
                consume_spirit(10, 1);
            rotation_z = -work_float_1;
            if (velocity_x < 0.0f)
                rotation_z = static_cast<float>(180.0 - work_float_1);
            if (velocity_x < 0.0f && sequence_index == 1)
                select_sequence(3);
            if (velocity_x >= 0.0f && sequence_index == 3)
                select_sequence(1);
            if (velocity_x < 0.0f && sequence_index == 2)
                select_sequence(4);
            if (velocity_x >= 0.0f && sequence_index == 4)
                select_sequence(2);
            if (sequence_time % 5 == 1) {
                emit_effect(125,
                    static_cast<float>(lookup_orientation_cosine_quantized_abs(work_float_1) * 100.0 * facing + position_x),
                    static_cast<float>((lookup_orientation_sine_quantized_abs(work_float_1) * 100.0 + position_y) + 100.0),
                    static_cast<unsigned char>(facing), 1);
            }
            if ((input_d == 0 && work_short_3 > 10) || spirit <= 0) {
                if ((input_d == 0 && work_short_3 > 10) || spirit <= 0) {
                reset_transform();
                if (sequence_index == 1 || sequence_index == 2) {
                    if (facing == 1) {
                        if (position_x > attack_state.opponent->position_x) {
                            facing = static_cast<signed char>(-facing);
                            velocity_x = -velocity_x;
                            select_sequence(6);
                        } else {
                            select_sequence(5);
                        }
                    } else {
                        if (position_x < attack_state.opponent->position_x) {
                            facing = static_cast<signed char>(-facing);
                            velocity_x = -velocity_x;
                            select_sequence(6);
                        } else {
                            select_sequence(5);
                        }
                    }
                }
                if (sequence_index == 3 || sequence_index == 4) {
                    if (facing == 1) {
                        if (position_x > attack_state.opponent->position_x) {
                            facing = static_cast<signed char>(-facing);
                            velocity_x = -velocity_x;
                            select_sequence(5);
                        } else {
                            select_sequence(6);
                        }
                    } else {
                        if (position_x < attack_state.opponent->position_x) {
                            facing = static_cast<signed char>(-facing);
                            velocity_x = -velocity_x;
                            select_sequence(5);
                        } else {
                            select_sequence(6);
                        }
                    }
                }
                return;
                }
            }
        }
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this);
            velocity_y = 0.0f;
            if (sequence_index < 5) {
                reset_transform();
                set_action(215);
            } else {
                set_action(10);
                zero_velocity_acceleration();
            }
        }
        return;
    }
        case 215:
        resolve_stage_surface_landing_transition();
        if (velocity_x > 0.0f) {
            velocity_x = static_cast<float>(velocity_x - 0.75);
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (velocity_x < 0.0f) {
            velocity_x = static_cast<float>(velocity_x + 0.75);
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        return;
        case 220:
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(10);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (is_at_stage_surface() || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (220 != 209 && 220 != 210 && 220 != 212
                && sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = static_cast<double>(position_x) + 50.0;
            emit_effect(123,
                static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                static_cast<unsigned char>(facing), 1);
        }
        if (220 != 211 && 220 != 212
                && sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = 220 == 208 || 220 == 220 ? 0.0f
                : 220 == 209 || 220 == 221 ? 8.0f
                : 220 == 210 || 220 == 222 ? -8.0f
                : 220 == 211 ? 3.0f : 9.0f;
            velocity_y = 220 == 208 || 220 == 220 ? 20.0f
                : 220 == 211 || 220 == 212 ? 15.0f : 17.5f;
            acceleration_y = 0.65f;
            landing_slide = 0;
            emit_effect(63, position_x, position_y, static_cast<unsigned char>(facing), 1);
        }
        return;
        case 221:
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(10);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (is_at_stage_surface() || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (221 != 209 && 221 != 210 && 221 != 212
                && sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = static_cast<double>(position_x) + 50.0;
            emit_effect(123,
                static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                static_cast<unsigned char>(facing), 1);
        }
        if (221 != 211 && 221 != 212
                && sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = 221 == 208 || 221 == 220 ? 0.0f
                : 221 == 209 || 221 == 221 ? 8.0f
                : 221 == 210 || 221 == 222 ? -8.0f
                : 221 == 211 ? 3.0f : 9.0f;
            velocity_y = 221 == 208 || 221 == 220 ? 20.0f
                : 221 == 211 || 221 == 212 ? 15.0f : 17.5f;
            acceleration_y = 0.65f;
            landing_slide = 0;
            emit_effect(63, position_x, position_y, static_cast<unsigned char>(facing), 1);
        }
        return;
        case 222:
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(10);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (is_at_stage_surface() || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (222 != 209 && 222 != 210 && 222 != 212
                && sequence_index == 1 && sequence_time % 5 == 0) {
            const double x_base = static_cast<double>(position_x) + 50.0;
            emit_effect(123,
                static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                static_cast<unsigned char>(facing), 1);
        }
        if (222 != 211 && 222 != 212
                && sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = 222 == 208 || 222 == 220 ? 0.0f
                : 222 == 209 || 222 == 221 ? 8.0f
                : 222 == 210 || 222 == 222 ? -8.0f
                : 222 == 211 ? 3.0f : 9.0f;
            velocity_y = 222 == 208 || 222 == 220 ? 20.0f
                : 222 == 211 || 222 == 212 ? 15.0f : 17.5f;
            acceleration_y = 0.65f;
            landing_slide = 0;
            emit_effect(63, position_x, position_y, static_cast<unsigned char>(facing), 1);
        }
        return;
        case 223:
        resolve_stage_surface_landing_transition();
        landing_slide = 1;
        advance_frame_and_dispatch();
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0) {
                const double x_base = static_cast<double>(position_x) + 50.0;
                emit_effect(124,
                    static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                    static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                    static_cast<unsigned char>(facing), 1);
            }
            work_short_0 = static_cast<short>(work_short_0 + 1);
            const int directed_input = static_cast<int>(static_cast<unsigned int>(facing)
                * static_cast<unsigned int>(input_horizontal));
            if ((directed_input <= 0 && work_short_0 > 12) || work_short_0 > 45) {
                set_action(204);
                return;
            }
        }
        if (sequence_index == 0 && frame_index == 3 && frame_timer == 0) {
            velocity_x = 7.5f;
            work_short_0 = static_cast<short>(work_short_0 + 1);
            const float effect_y = static_cast<float>(position_y + 80.0);
            const float effect_x = static_cast<float>(facing * 80 + position_x);
            emit_effect(125, effect_x, effect_y, static_cast<unsigned char>(facing), 1);
            emit_effect(126, position_x, static_cast<float>(position_y + 80.0),
                static_cast<unsigned char>(facing), 1);
            dispatch_indexed_event_member(31);
        }
        return;
        case 224:
        landing_sequence = 3;
        if (sequence_index == 0 || sequence_index == landing_sequence)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 1 || sequence_index == 2)
            velocity_y = static_cast<float>(velocity_y - 0.5);
        if (sequence_index == 3) {
            velocity_x = static_cast<float>(velocity_x + 2.0);
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (!is_at_stage_surface() && sequence_time % 5 == 0) {
            const double x_base = static_cast<double>(position_x) + 50.0;
            emit_effect(124,
                static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                static_cast<unsigned char>(-facing), 1);
        }
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())
                && sequence_index < landing_sequence) {
            velocity_y = 0.0f;
            position_y = stage_surface_height_at_x(this);
                select_sequence(landing_sequence);
                return;
        }
        if (advance_frame_and_dispatch()) {
            set_action(0);
            velocity_x = 0.0f;
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0
                && sequence_index == 1 && work_short_0 == 0) {
            work_short_0 = 1;
            velocity_x = -14.0f;
            velocity_y = 4.0f;
            const float effect_y = static_cast<float>(position_y + 80.0);
            emit_fighter_effect_byte_direction(125, position_x, effect_y, static_cast<unsigned char>(-facing), 1);
            emit_fighter_effect_byte_direction(126, position_x, static_cast<float>(position_y + 80.0),
                static_cast<unsigned char>(-facing), 1);
            dispatch_indexed_event_member(31);
        }
        return;
        case 225:
        if (sequence_index >= 1)
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(10);
            return;
        }
        if (sequence_index == 2 && sequence_time % 5 == 0) {
            const double x_base = static_cast<double>(position_x) + 50.0;
            emit_effect(124,
                static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                static_cast<unsigned char>(-facing), 1);
        }
        if (advance_frame_and_dispatch())
            set_action(9);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            velocity_x = -10.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.45f;
            const float effect_y = static_cast<float>(position_y + 120.0);
            const float effect_x = position_x;
            emit_fighter_effect_byte_direction(125, effect_x, effect_y,
                static_cast<unsigned char>(-facing), 1);
            emit_fighter_effect_byte_direction(126, position_x,
                static_cast<float>(position_y + 120.0),
                static_cast<unsigned char>(-facing), 1);
            dispatch_indexed_event_member(31);
        }
        return;
        case 226:
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (!static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            if (sequence_index == 2 && sequence_time % 5 == 0) {
                const double x_base = static_cast<double>(position_x) + 50.0;
                emit_effect(124,
                    static_cast<float>(x_base - static_cast<float>(mt19937_next_u32() % 100)),
                    static_cast<float>(static_cast<float>(mt19937_next_u32() % 200) + position_y),
                    static_cast<unsigned char>(facing), 1);
            }
            if (advance_frame_and_dispatch())
                set_action(9);
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 1) {
                work_short_0 = 0;
                velocity_x = 10.0f;
                velocity_y = 4.0f;
                acceleration_y = 0.45f;
                const float effect_y = static_cast<float>(position_y + 110.0);
                const float effect_x = static_cast<float>(facing * 80 + position_x);
                emit_fighter_effect_byte_direction(125, effect_x, effect_y,
                    static_cast<unsigned char>(facing), 1);
                emit_fighter_effect_byte_direction(126, position_x,
                    static_cast<float>(position_y + 110.0),
                    static_cast<unsigned char>(facing), 1);
                dispatch_indexed_event_member(31);
            }
            if (sequence_time != 0 || frame_timer != 0 || frame_index != 0)
                return;
            if (sequence_index == 3)
                face_opponent_and_flip_horizontal_velocity();
            return;
        }
        zero_velocity_acceleration();
        position_y = stage_surface_height_at_x(this);
        set_action(10);
        return;
        case 300: {
        resolve_stage_surface_landing_transition();
        reimu_directional_result = try_dispatch_directional_action_208_210(0);
        if (reimu_directional_result)
            return;
        if (landing_slide != reimu_directional_result) {
            velocity_x = static_cast<float>(velocity_x - 0.5);
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                landing_slide = 0;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(0);
            if (frame_timer == 0 && frame_index == 3) {
                dispatch_indexed_event_member(27);
                landing_slide = 0;
            }
            return;
        }
    }
reimu_action_300_320_event_gate:
    if (frame_timer == 0 && frame_index == 3) {
        dispatch_indexed_event_member(27);
        landing_slide = 0;
    }
    return;

// Shared source fragment for the first middle-table group; no function boundary.
        case 301:
        resolve_stage_surface_landing_transition();
        if (try_dispatch_directional_action_208_210(0))
            return;
        if (landing_slide != 0) {
            velocity_x = static_cast<float>(velocity_x - 0.5);
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                landing_slide = 0;
            }
        }
        if (frame_index > 4) {
            velocity_x = static_cast<float>(velocity_x - 1.5);
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (frame_timer == 0 && frame_index == 4) {
            dispatch_indexed_event_member(27);
            velocity_x = 5.0f;
            landing_slide = 0;
        }
        return;
        case 302:
        resolve_stage_surface_landing_transition();
        if (try_dispatch_directional_action_208_210(1))
            return;
        if (frame_index < 4 && input_a == 0)
            work_flag_0 = 0;
        if (velocity_x > 0.0f)
            velocity_x = static_cast<float>(velocity_x - 1.5);
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1)
            set_action(0);
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 3) {
                if (work_flag_0 == 1) {
                    next_sequence_block();
                    emit_effect(62,
                        static_cast<float>(static_cast<float>(facing * 40) + position_x),
                        static_cast<float>(position_y + 70.0),
                        static_cast<unsigned char>(facing), 1);
                    return;
                }
                velocity_x = 20.0f;
            }
            if (frame_timer == 0 && frame_index == 4) {
                dispatch_indexed_event_member(28);
                const float parameters[3] = {0.0f, 0.0f, 1.0f};
                spawn_owned_object_via_manager(848,
                    static_cast<float>(static_cast<float>(facing * 130) + position_x),
                    static_cast<float>(position_y + 80.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            }
        }
        if (sequence_index == 1 && frame_timer == 0) {
            if (frame_index == 1)
                velocity_x = 20.0f;
            if (frame_timer == 0 && frame_index == 1) {
                dispatch_indexed_event_member(28);
                const float parameters[3] = {0.0f, 0.0f, 1.0f};
                spawn_owned_object_via_manager(848,
                    static_cast<float>(static_cast<float>(facing * 130) + position_x),
                    static_cast<float>(position_y + 80.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            }
        }
        return;
        case 303:
        resolve_stage_surface_landing_transition();
        if (try_dispatch_directional_action_208_210(0))
            return;
        if (static_cast<signed char>(landing_slide) > 0) {
            velocity_x = static_cast<float>(velocity_x - static_cast<double>(0.6f));
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                landing_slide = 0;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(2);
        if (frame_timer == 0 && frame_index < 12)
            attack_state.collision_result = 0;
        if (frame_timer == 0 && frame_index == 3)
            dispatch_indexed_event_member(27);
        if (frame_timer == 0 && frame_index == 5)
            dispatch_indexed_event_member(27);
        if (frame_timer == 0 && frame_index == 7)
            dispatch_indexed_event_member(27);
        if (frame_timer == 0 && frame_index == 9)
            dispatch_indexed_event_member(27);
        return;
        case 304:
        if (sequence_index == 0 || sequence_index == 2
                || sequence_index == 5 || sequence_index == 6)
            resolve_stage_surface_landing_transition();
        if (input_a == 0)
            work_flag_0 = 0;
        if (sequence_index == 1) {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                acceleration_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                select_sequence(2);
            }
        }
        if (sequence_index == 2) {
            velocity_x = static_cast<float>(velocity_x - 1.5);
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (sequence_index == 4) {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                dispatch_indexed_event_member(29);
            }
        }
        if (sequence_index == 5 && sequence_time >= 12) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 6) {
            velocity_x = static_cast<float>(velocity_x - 1.0);
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                landing_slide = 0;
            }
        }
        if (velocity_x > 14.0f)
            velocity_x = static_cast<float>(velocity_x - 0.5);
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            if (work_flag_0 == 1) {
                select_sequence(3);
                emit_effect(62, static_cast<float>(position_x + 0.0),
                    static_cast<float>(position_y + 50.0),
                    static_cast<unsigned char>(facing), 1);
                return;
            }
            landing_slide = 0;
            dispatch_indexed_event_member(28);
            velocity_x = 10.0f;
            velocity_y = 12.0f;
            acceleration_y = 0.75f;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 3) {
            set_action(0);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 4) {
            velocity_x = 18.0f;
            velocity_y = 5.0f;
            acceleration_y = 1.0f;
        }
        return;
        case 305:
        resolve_stage_surface_landing_transition();
        if (try_dispatch_directional_action_208_210(1))
            return;
        if (frame_index > 4 && velocity_x > 0.0f)
            velocity_x = static_cast<float>(velocity_x - 1.0);
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (advance_frame_and_dispatch())
            set_action(0);
        if (frame_timer == 0 && frame_index == 3)
            velocity_x = 10.0f;
        if (frame_timer == 0 && frame_index == 4)
            dispatch_indexed_event_member(27);
        return;
        case 306:
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(10);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (306 == 306 && sequence_index == 1 && sequence_time > 12)
            next_sequence_block();
        if (306 == 307 && frame_index > 2) {
            velocity_x = static_cast<float>(velocity_x - 0.5);
            if (velocity_x < 6.0f)
                velocity_x = 6.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(9);
        if (306 == 306 && sequence_index == 0
                && frame_index == 1 && frame_timer == 0) {
            dispatch_indexed_event_member(27);
            const float parameters[3] = {0.0f, 0.0f, 3.0f};
            spawn_owned_object_via_manager(848,
                static_cast<float>(static_cast<float>(facing * 150) + position_x),
                static_cast<float>(position_y + 65.0),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
        }
        if (306 == 307 && frame_timer == 0 && frame_index == 2) {
            dispatch_indexed_event_member(29);
            velocity_x = 15.0f;
            velocity_y = 5.0f;
            acceleration_y = 0.35f;
        }
        if (306 == 308) {
            if (frame_timer == 0 && frame_index == 4) {
                dispatch_indexed_event_member(29);
                const float parameters[3] = {0.0f, 0.0f, 5.0f};
                spawn_owned_object_via_manager(848, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            }
            if (sequence_index == 1 && sequence_time > 10)
                next_sequence_block();
        }
        if (306 == 309 && frame_timer == 0 && frame_index == 2) {
            dispatch_indexed_event_member(29);
            velocity_x = 5.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.9f;
        }
        return;
        case 307:
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(10);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (307 == 306 && sequence_index == 1 && sequence_time > 12)
            next_sequence_block();
        if (307 == 307 && frame_index > 2) {
            velocity_x = static_cast<float>(velocity_x - 0.5);
            if (velocity_x < 6.0f)
                velocity_x = 6.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(9);
        if (307 == 306 && sequence_index == 0
                && frame_index == 1 && frame_timer == 0) {
            dispatch_indexed_event_member(27);
            const float parameters[3] = {0.0f, 0.0f, 3.0f};
            spawn_owned_object_via_manager(848,
                static_cast<float>(static_cast<float>(facing * 150) + position_x),
                static_cast<float>(position_y + 65.0),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
        }
        if (307 == 307 && frame_timer == 0 && frame_index == 2) {
            dispatch_indexed_event_member(29);
            velocity_x = 15.0f;
            velocity_y = 5.0f;
            acceleration_y = 0.35f;
        }
        if (307 == 308) {
            if (frame_timer == 0 && frame_index == 4) {
                dispatch_indexed_event_member(29);
                const float parameters[3] = {0.0f, 0.0f, 5.0f};
                spawn_owned_object_via_manager(848, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            }
            if (sequence_index == 1 && sequence_time > 10)
                next_sequence_block();
        }
        if (307 == 309 && frame_timer == 0 && frame_index == 2) {
            dispatch_indexed_event_member(29);
            velocity_x = 5.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.9f;
        }
        return;
        case 308:
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(10);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (308 == 306 && sequence_index == 1 && sequence_time > 12)
            next_sequence_block();
        if (308 == 307 && frame_index > 2) {
            velocity_x = static_cast<float>(velocity_x - 0.5);
            if (velocity_x < 6.0f)
                velocity_x = 6.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(9);
        if (308 == 306 && sequence_index == 0
                && frame_index == 1 && frame_timer == 0) {
            dispatch_indexed_event_member(27);
            const float parameters[3] = {0.0f, 0.0f, 3.0f};
            spawn_owned_object_via_manager(848,
                static_cast<float>(static_cast<float>(facing * 150) + position_x),
                static_cast<float>(position_y + 65.0),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
        }
        if (308 == 307 && frame_timer == 0 && frame_index == 2) {
            dispatch_indexed_event_member(29);
            velocity_x = 15.0f;
            velocity_y = 5.0f;
            acceleration_y = 0.35f;
        }
        if (308 == 308) {
            if (frame_timer == 0 && frame_index == 4) {
                dispatch_indexed_event_member(29);
                const float parameters[3] = {0.0f, 0.0f, 5.0f};
                spawn_owned_object_via_manager(848, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            }
            if (sequence_index == 1 && sequence_time > 10)
                next_sequence_block();
        }
        if (308 == 309 && frame_timer == 0 && frame_index == 2) {
            dispatch_indexed_event_member(29);
            velocity_x = 5.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.9f;
        }
        return;
        case 309:
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(10);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (309 == 306 && sequence_index == 1 && sequence_time > 12)
            next_sequence_block();
        if (309 == 307 && frame_index > 2) {
            velocity_x = static_cast<float>(velocity_x - 0.5);
            if (velocity_x < 6.0f)
                velocity_x = 6.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(9);
        if (309 == 306 && sequence_index == 0
                && frame_index == 1 && frame_timer == 0) {
            dispatch_indexed_event_member(27);
            const float parameters[3] = {0.0f, 0.0f, 3.0f};
            spawn_owned_object_via_manager(848,
                static_cast<float>(static_cast<float>(facing * 150) + position_x),
                static_cast<float>(position_y + 65.0),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
        }
        if (309 == 307 && frame_timer == 0 && frame_index == 2) {
            dispatch_indexed_event_member(29);
            velocity_x = 15.0f;
            velocity_y = 5.0f;
            acceleration_y = 0.35f;
        }
        if (309 == 308) {
            if (frame_timer == 0 && frame_index == 4) {
                dispatch_indexed_event_member(29);
                const float parameters[3] = {0.0f, 0.0f, 5.0f};
                spawn_owned_object_via_manager(848, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            }
            if (sequence_index == 1 && sequence_time > 10)
                next_sequence_block();
        }
        if (309 == 309 && frame_timer == 0 && frame_index == 2) {
            dispatch_indexed_event_member(29);
            velocity_x = 5.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.9f;
        }
        return;
        case 310:
        if (attack_state.collision_result != 0) {
            work_short_0 = static_cast<short>(work_short_0 + 1);
            if (work_short_0 > 5) {
                attack_state.collision_result = 0;
                work_short_0 = 0;
            }
        }
        if (sequence_index == 1) {
            velocity_y = static_cast<float>(velocity_y - acceleration_y * 0.5);
            rotation_z = static_cast<float>(rotation_z + 40.0);
            if (sequence_time % 15 == 0)
                dispatch_indexed_event_member(27);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                next_sequence_block();
                rotation_z = 0.0f;
                return;
            }
        }
        if (sequence_index == 2) {
            velocity_x = static_cast<float>(velocity_x - 1.0);
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        return;
        case 320: {
        resolve_stage_surface_landing_transition();
        reimu_directional_result = try_dispatch_directional_action_208_210(0);
        if (reimu_directional_result)
            return;
        if (landing_slide == reimu_directional_result)
            goto reimu_action_320_advance;
        velocity_x = static_cast<float>(velocity_x - 0.5);
        if (velocity_x < 0.0f) {
            velocity_x = 0.0f;
            landing_slide = 0;
        }
reimu_action_320_advance:
        if (advance_frame_and_dispatch())
            set_action(0);

        goto reimu_action_300_320_event_gate;
    }
        case 321:
        resolve_stage_surface_landing_transition();
        if (try_dispatch_directional_action_208_210(0))
            return;
        if (frame_index > 1) {
            velocity_x = static_cast<float>(velocity_x - 2.0);
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (frame_timer == 0 && frame_index == 2) {
            dispatch_indexed_event_member(28);
            landing_slide = 0;
        }
        return;
        case 322:
        resolve_stage_surface_landing_transition();
        if (try_dispatch_directional_action_208_210(1))
            return;
        if (velocity_x > 0.0f)
            velocity_x = static_cast<float>(velocity_x - 0.75);
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1)
            set_action(0);
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 3)
                velocity_x = 17.5f;
            if (frame_timer == 0 && frame_index == 5)
                dispatch_indexed_event_member(28);
        }
        return;

// Shared middle-table statements; not an original callable boundary.
        case 400: {
        const bool aerial = 400 == 404 || 400 == 406;
        if (!aerial || sequence_index == 8)
            resolve_stage_surface_landing_transition();
        if (aerial) {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())
                    && sequence_index < 8) {
                select_sequence(8);
                air_action_count = 0;
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                work_short_0 = 0;
                return;
            }
        }
        if (sequence_index == 0 && input_b == 0)
            work_flag_0 = 0;
        if (work_short_0 > 0) {
            work_short_0 = static_cast<short>(work_short_0 + 1);
            if (work_flag_0 == 0) {
                if (work_short_0 % 3 == 1 && work_short_1 < 5) {
                    attack_state.collision_result = 1;
                    if (aerial)
                        charge_card_gauge(10);
                    if (work_short_1 == 0)
                        consume_spirit(200, 45);
                    if (400 == 401)
                        charge_card_gauge(10);
                    const int x_offset = 400 == 400 ? 114
                        : 400 == 401 ? 90 : 400 == 404 ? 83 : 67;
                    const double y_offset = 400 == 400 ? 96.0
                        : 400 == 401 ? 158.0 : 400 == 404 ? 117.0 : 75.0;
                    float parameters[3] = {
                        static_cast<float>((work_short_1 - 2) * 5 + work_short_2), 15.0f, 0.0f};
                    if (400 == 400)
                        charge_card_gauge(10);
                    spawn_owned_object_via_manager(800,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    dispatch_character_wave_handle(0);
                    work_short_1 = static_cast<short>(work_short_1 + 1);
                }
            } else {
                if (work_short_0 % 3 == 1 && work_short_1 < 5) {
                    attack_state.collision_result = 1;
                    if (aerial)
                        charge_card_gauge(10);
                    if (work_short_1 == 0)
                        consume_spirit(200, 45);
                    if (400 == 401)
                        charge_card_gauge(10);
                    const int x_offset = 400 == 400 ? 114
                        : 400 == 401 ? 90 : 400 == 404 ? 83 : 67;
                    const double y_offset = 400 == 400 ? 96.0
                        : 400 == 401 ? 158.0 : 400 == 404 ? 117.0 : 75.0;
                    float parameters[3] = {
                        static_cast<float>((work_short_1 - 2) * 5 + work_short_2), 15.0f, 0.0f};
                    if (400 == 400)
                        charge_card_gauge(10);
                    { int count = 0; do {
                        parameters[0] = static_cast<float>(
                            AnimationObjectBase::selector_random_range(0, 30) + work_short_2 - 15);
                        parameters[1] = static_cast<float>(
                            15 - AnimationObjectBase::selector_random_range(0, 5));
                        spawn_owned_object_via_manager(800,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    } while (++count < 2); }
                    dispatch_character_wave_handle(0);
                    work_short_1 = static_cast<short>(work_short_1 + 1);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1 && work_flag_0 == 1) {
            if (400 != 406)
                select_sequence(4);
            emit_effect(62,
                aerial ? static_cast<float>(position_x - static_cast<float>(facing * 35))
                       : static_cast<float>(static_cast<float>(facing * 65) + position_x),
                static_cast<float>(position_y + (aerial ? 135.0 : 55.0)),
                static_cast<unsigned char>(facing), 1);
            if (400 == 406)
                select_sequence(4);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 2) {
            const float delta_x = static_cast<float>(
                (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
            const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
            work_short_2 = static_cast<short>(-angle);
            const short lower = 400 == 401 ? -60 : 400 == 406 ? 40 : -30;
            const short upper = 400 == 401 ? -40 : 400 == 406 ? 60 : 30;
            if (work_short_2 < lower)
                work_short_2 = lower;
            if (work_short_2 > upper)
                work_short_2 = upper;
            work_short_0 = 1;
        }
        if (sequence_index == 2 && sequence_time > 20) {
            next_sequence_block();
            if (aerial)
                acceleration_y = 0.35f;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 4)
            set_action(aerial ? 9 : 0);
        if (sequence_index == 4 && sequence_time > 15)
            next_sequence_block();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 6) {
            const float delta_x = static_cast<float>(
                (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
            const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
            work_short_2 = static_cast<short>(-angle);
            const short lower = 400 == 401 ? -60 : 400 == 406 ? 40 : -30;
            const short upper = 400 == 401 ? -40 : 400 == 406 ? 60 : 30;
            if (work_short_2 < lower)
                work_short_2 = lower;
            if (work_short_2 > upper)
                work_short_2 = upper;
            work_short_0 = 1;
        }
        if (sequence_index == 6 && sequence_time > (aerial ? 28 : 20)) {
            next_sequence_block();
            if (aerial)
                acceleration_y = 0.35f;
        }
        if (aerial && sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 8)
            set_action(9);
        return;
    }
        case 401: {
        const bool aerial = 401 == 404 || 401 == 406;
        if (!aerial || sequence_index == 8)
            resolve_stage_surface_landing_transition();
        if (aerial) {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())
                    && sequence_index < 8) {
                select_sequence(8);
                air_action_count = 0;
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                work_short_0 = 0;
                return;
            }
        }
        if (sequence_index == 0 && input_b == 0)
            work_flag_0 = 0;
        if (work_short_0 > 0) {
            work_short_0 = static_cast<short>(work_short_0 + 1);
            if (work_flag_0 == 0) {
                if (work_short_0 % 3 == 1 && work_short_1 < 5) {
                    attack_state.collision_result = 1;
                    if (aerial)
                        charge_card_gauge(10);
                    if (work_short_1 == 0)
                        consume_spirit(200, 45);
                    if (401 == 401)
                        charge_card_gauge(10);
                    const int x_offset = 401 == 400 ? 114
                        : 401 == 401 ? 90 : 401 == 404 ? 83 : 67;
                    const double y_offset = 401 == 400 ? 96.0
                        : 401 == 401 ? 158.0 : 401 == 404 ? 117.0 : 75.0;
                    float parameters[3] = {
                        static_cast<float>((work_short_1 - 2) * 5 + work_short_2), 15.0f, 0.0f};
                    if (401 == 400)
                        charge_card_gauge(10);
                    spawn_owned_object_via_manager(800,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    dispatch_character_wave_handle(0);
                    work_short_1 = static_cast<short>(work_short_1 + 1);
                }
            } else {
                if (work_short_0 % 3 == 1 && work_short_1 < 5) {
                    attack_state.collision_result = 1;
                    if (aerial)
                        charge_card_gauge(10);
                    if (work_short_1 == 0)
                        consume_spirit(200, 45);
                    if (401 == 401)
                        charge_card_gauge(10);
                    const int x_offset = 401 == 400 ? 114
                        : 401 == 401 ? 90 : 401 == 404 ? 83 : 67;
                    const double y_offset = 401 == 400 ? 96.0
                        : 401 == 401 ? 158.0 : 401 == 404 ? 117.0 : 75.0;
                    float parameters[3] = {
                        static_cast<float>((work_short_1 - 2) * 5 + work_short_2), 15.0f, 0.0f};
                    if (401 == 400)
                        charge_card_gauge(10);
                    { int count = 0; do {
                        parameters[0] = static_cast<float>(
                            AnimationObjectBase::selector_random_range(0, 30) + work_short_2 - 15);
                        parameters[1] = static_cast<float>(
                            15 - AnimationObjectBase::selector_random_range(0, 5));
                        spawn_owned_object_via_manager(800,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    } while (++count < 2); }
                    dispatch_character_wave_handle(0);
                    work_short_1 = static_cast<short>(work_short_1 + 1);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1 && work_flag_0 == 1) {
            if (401 != 406)
                select_sequence(4);
            emit_effect(62,
                aerial ? static_cast<float>(position_x - static_cast<float>(facing * 35))
                       : static_cast<float>(static_cast<float>(facing * 65) + position_x),
                static_cast<float>(position_y + (aerial ? 135.0 : 55.0)),
                static_cast<unsigned char>(facing), 1);
            if (401 == 406)
                select_sequence(4);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 2) {
            const float delta_x = static_cast<float>(
                (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
            const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
            work_short_2 = static_cast<short>(-angle);
            const short lower = 401 == 401 ? -60 : 401 == 406 ? 40 : -30;
            const short upper = 401 == 401 ? -40 : 401 == 406 ? 60 : 30;
            if (work_short_2 < lower)
                work_short_2 = lower;
            if (work_short_2 > upper)
                work_short_2 = upper;
            work_short_0 = 1;
        }
        if (sequence_index == 2 && sequence_time > 20) {
            next_sequence_block();
            if (aerial)
                acceleration_y = 0.35f;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 4)
            set_action(aerial ? 9 : 0);
        if (sequence_index == 4 && sequence_time > 15)
            next_sequence_block();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 6) {
            const float delta_x = static_cast<float>(
                (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
            const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
            work_short_2 = static_cast<short>(-angle);
            const short lower = 401 == 401 ? -60 : 401 == 406 ? 40 : -30;
            const short upper = 401 == 401 ? -40 : 401 == 406 ? 60 : 30;
            if (work_short_2 < lower)
                work_short_2 = lower;
            if (work_short_2 > upper)
                work_short_2 = upper;
            work_short_0 = 1;
        }
        if (sequence_index == 6 && sequence_time > (aerial ? 28 : 20)) {
            next_sequence_block();
            if (aerial)
                acceleration_y = 0.35f;
        }
        if (aerial && sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 8)
            set_action(9);
        return;
    }
        case 402:
        resolve_stage_surface_landing_transition();
        if (work_short_0 > 0) {
            work_short_0 = static_cast<short>(work_short_0 + 1);
            if (work_short_4 != 0 && work_short_0 % 3 == 1 && work_short_1 < 5)
                work_short_1 = static_cast<short>(work_short_1 + 1);
        }
        if (sequence_index == 2 && sequence_time > 10) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(2);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 2) {
            attack_state.collision_result = 1;
            charge_card_gauge(30);
            float parameters[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(807,
                static_cast<float>(static_cast<float>(facing * 94) + position_x),
                position_y, static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            parameters[2] = 1.0f;
            spawn_owned_object_via_manager(807,
                static_cast<float>(static_cast<float>(facing * 94) + position_x),
                position_y, static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            dispatch_character_wave_handle(1);
            consume_spirit(200, 45);
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 4)
            set_action(2);
        return;
        case 404: {
        const bool aerial = 404 == 404 || 404 == 406;
        if (!aerial || sequence_index == 8)
            resolve_stage_surface_landing_transition();
        if (aerial) {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())
                    && sequence_index < 8) {
                select_sequence(8);
                air_action_count = 0;
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                work_short_0 = 0;
                return;
            }
        }
        if (sequence_index == 0 && input_b == 0)
            work_flag_0 = 0;
        if (work_short_0 > 0) {
            work_short_0 = static_cast<short>(work_short_0 + 1);
            if (work_flag_0 == 0) {
                if (work_short_0 % 3 == 1 && work_short_1 < 5) {
                    attack_state.collision_result = 1;
                    if (aerial)
                        charge_card_gauge(10);
                    if (work_short_1 == 0)
                        consume_spirit(200, 45);
                    if (404 == 401)
                        charge_card_gauge(10);
                    const int x_offset = 404 == 400 ? 114
                        : 404 == 401 ? 90 : 404 == 404 ? 83 : 67;
                    const double y_offset = 404 == 400 ? 96.0
                        : 404 == 401 ? 158.0 : 404 == 404 ? 117.0 : 75.0;
                    float parameters[3] = {
                        static_cast<float>((work_short_1 - 2) * 5 + work_short_2), 15.0f, 0.0f};
                    if (404 == 400)
                        charge_card_gauge(10);
                    spawn_owned_object_via_manager(800,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    dispatch_character_wave_handle(0);
                    work_short_1 = static_cast<short>(work_short_1 + 1);
                }
            } else {
                if (work_short_0 % 3 == 1 && work_short_1 < 5) {
                    attack_state.collision_result = 1;
                    if (aerial)
                        charge_card_gauge(10);
                    if (work_short_1 == 0)
                        consume_spirit(200, 45);
                    if (404 == 401)
                        charge_card_gauge(10);
                    const int x_offset = 404 == 400 ? 114
                        : 404 == 401 ? 90 : 404 == 404 ? 83 : 67;
                    const double y_offset = 404 == 400 ? 96.0
                        : 404 == 401 ? 158.0 : 404 == 404 ? 117.0 : 75.0;
                    float parameters[3] = {
                        static_cast<float>((work_short_1 - 2) * 5 + work_short_2), 15.0f, 0.0f};
                    if (404 == 400)
                        charge_card_gauge(10);
                    { int count = 0; do {
                        parameters[0] = static_cast<float>(
                            AnimationObjectBase::selector_random_range(0, 30) + work_short_2 - 15);
                        parameters[1] = static_cast<float>(
                            15 - AnimationObjectBase::selector_random_range(0, 5));
                        spawn_owned_object_via_manager(800,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    } while (++count < 2); }
                    dispatch_character_wave_handle(0);
                    work_short_1 = static_cast<short>(work_short_1 + 1);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1 && work_flag_0 == 1) {
            if (404 != 406)
                select_sequence(4);
            emit_effect(62,
                aerial ? static_cast<float>(position_x - static_cast<float>(facing * 35))
                       : static_cast<float>(static_cast<float>(facing * 65) + position_x),
                static_cast<float>(position_y + (aerial ? 135.0 : 55.0)),
                static_cast<unsigned char>(facing), 1);
            if (404 == 406)
                select_sequence(4);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 2) {
            const float delta_x = static_cast<float>(
                (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
            const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
            work_short_2 = static_cast<short>(-angle);
            const short lower = 404 == 401 ? -60 : 404 == 406 ? 40 : -30;
            const short upper = 404 == 401 ? -40 : 404 == 406 ? 60 : 30;
            if (work_short_2 < lower)
                work_short_2 = lower;
            if (work_short_2 > upper)
                work_short_2 = upper;
            work_short_0 = 1;
        }
        if (sequence_index == 2 && sequence_time > 20) {
            next_sequence_block();
            if (aerial)
                acceleration_y = 0.35f;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 4)
            set_action(aerial ? 9 : 0);
        if (sequence_index == 4 && sequence_time > 15)
            next_sequence_block();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 6) {
            const float delta_x = static_cast<float>(
                (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
            const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
            work_short_2 = static_cast<short>(-angle);
            const short lower = 404 == 401 ? -60 : 404 == 406 ? 40 : -30;
            const short upper = 404 == 401 ? -40 : 404 == 406 ? 60 : 30;
            if (work_short_2 < lower)
                work_short_2 = lower;
            if (work_short_2 > upper)
                work_short_2 = upper;
            work_short_0 = 1;
        }
        if (sequence_index == 6 && sequence_time > (aerial ? 28 : 20)) {
            next_sequence_block();
            if (aerial)
                acceleration_y = 0.35f;
        }
        if (aerial && sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 8)
            set_action(9);
        return;
    }
        case 406: {
        const bool aerial = 406 == 404 || 406 == 406;
        if (!aerial || sequence_index == 8)
            resolve_stage_surface_landing_transition();
        if (aerial) {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())
                    && sequence_index < 8) {
                select_sequence(8);
                air_action_count = 0;
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                work_short_0 = 0;
                return;
            }
        }
        if (sequence_index == 0 && input_b == 0)
            work_flag_0 = 0;
        if (work_short_0 > 0) {
            work_short_0 = static_cast<short>(work_short_0 + 1);
            if (work_flag_0 == 0) {
                if (work_short_0 % 3 == 1 && work_short_1 < 5) {
                    attack_state.collision_result = 1;
                    if (aerial)
                        charge_card_gauge(10);
                    if (work_short_1 == 0)
                        consume_spirit(200, 45);
                    if (406 == 401)
                        charge_card_gauge(10);
                    const int x_offset = 406 == 400 ? 114
                        : 406 == 401 ? 90 : 406 == 404 ? 83 : 67;
                    const double y_offset = 406 == 400 ? 96.0
                        : 406 == 401 ? 158.0 : 406 == 404 ? 117.0 : 75.0;
                    float parameters[3] = {
                        static_cast<float>((work_short_1 - 2) * 5 + work_short_2), 15.0f, 0.0f};
                    if (406 == 400)
                        charge_card_gauge(10);
                    spawn_owned_object_via_manager(800,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    dispatch_character_wave_handle(0);
                    work_short_1 = static_cast<short>(work_short_1 + 1);
                }
            } else {
                if (work_short_0 % 3 == 1 && work_short_1 < 5) {
                    attack_state.collision_result = 1;
                    if (aerial)
                        charge_card_gauge(10);
                    if (work_short_1 == 0)
                        consume_spirit(200, 45);
                    if (406 == 401)
                        charge_card_gauge(10);
                    const int x_offset = 406 == 400 ? 114
                        : 406 == 401 ? 90 : 406 == 404 ? 83 : 67;
                    const double y_offset = 406 == 400 ? 96.0
                        : 406 == 401 ? 158.0 : 406 == 404 ? 117.0 : 75.0;
                    float parameters[3] = {
                        static_cast<float>((work_short_1 - 2) * 5 + work_short_2), 15.0f, 0.0f};
                    if (406 == 400)
                        charge_card_gauge(10);
                    { int count = 0; do {
                        parameters[0] = static_cast<float>(
                            AnimationObjectBase::selector_random_range(0, 30) + work_short_2 - 15);
                        parameters[1] = static_cast<float>(
                            15 - AnimationObjectBase::selector_random_range(0, 5));
                        spawn_owned_object_via_manager(800,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    } while (++count < 2); }
                    dispatch_character_wave_handle(0);
                    work_short_1 = static_cast<short>(work_short_1 + 1);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1 && work_flag_0 == 1) {
            if (406 != 406)
                select_sequence(4);
            emit_effect(62,
                aerial ? static_cast<float>(position_x - static_cast<float>(facing * 35))
                       : static_cast<float>(static_cast<float>(facing * 65) + position_x),
                static_cast<float>(position_y + (aerial ? 135.0 : 55.0)),
                static_cast<unsigned char>(facing), 1);
            if (406 == 406)
                select_sequence(4);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 2) {
            const float delta_x = static_cast<float>(
                (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
            const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
            work_short_2 = static_cast<short>(-angle);
            const short lower = 406 == 401 ? -60 : 406 == 406 ? 40 : -30;
            const short upper = 406 == 401 ? -40 : 406 == 406 ? 60 : 30;
            if (work_short_2 < lower)
                work_short_2 = lower;
            if (work_short_2 > upper)
                work_short_2 = upper;
            work_short_0 = 1;
        }
        if (sequence_index == 2 && sequence_time > 20) {
            next_sequence_block();
            if (aerial)
                acceleration_y = 0.35f;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 4)
            set_action(aerial ? 9 : 0);
        if (sequence_index == 4 && sequence_time > 15)
            next_sequence_block();
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 6) {
            const float delta_x = static_cast<float>(
                (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
            const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
            work_short_2 = static_cast<short>(-angle);
            const short lower = 406 == 401 ? -60 : 406 == 406 ? 40 : -30;
            const short upper = 406 == 401 ? -40 : 406 == 406 ? 60 : 30;
            if (work_short_2 < lower)
                work_short_2 = lower;
            if (work_short_2 > upper)
                work_short_2 = upper;
            work_short_0 = 1;
        }
        if (sequence_index == 6 && sequence_time > (aerial ? 28 : 20)) {
            next_sequence_block();
            if (aerial)
                acceleration_y = 0.35f;
        }
        if (aerial && sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 8)
            set_action(9);
        return;
    }
        case 408:
        if (sequence_index == 1 || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 0 && frame_index == 2) {
            velocity_y = static_cast<float>(velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                acceleration_y = 0.0f;
                velocity_y = 0.0f;
                next_sequence_block();
                dispatch_indexed_event_member(29);
            }
        }
        if (sequence_index == 1 && sequence_time > 10)
            next_sequence_block();
        if (sequence_index == 2) {
            velocity_x = static_cast<float>(velocity_x - 1.0);
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_index == 0 && frame_index == 2 && frame_timer == 0) {
            velocity_y = 3.5f;
            acceleration_y = 0.75f;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1)
            dispatch_indexed_event_member(28);
        return;

// Middle shot/movement source, included directly in the staged root method.
        case 410: {
        const bool aerial = false;
        if (!aerial || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (aerial && ((sequence_index == 0 && frame_index >= 8)
                || (sequence_index == 2 && frame_index >= 4))) {
            acceleration_y = 0.6f;
            velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(3);
                return;
            }
        }
        if (input_c == 0)
            work_flag_0 = 0;
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0
                && sequence_index == 1) {
            set_action(aerial ? 9 : 0);
            return;
        }
        if (aerial && sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 3) {
            set_action(9);
            return;
        }
        if (sequence_index != 0)
            goto reimu_action410_after_frame_gates;
        register unsigned short frame_timer_value = frame_timer;
        switch (frame_timer_value) {
        case 0:
            break;
        default:
            goto reimu_action410_frame3_done;
        }
        if (frame_index != (aerial ? 4 : 6))
            goto reimu_action410_frame3_done;
        if (work_flag_0 != static_cast<unsigned char>(frame_timer_value)) {
            register int frame3_direction =
                static_cast<unsigned char>(facing);
            emit_effect(62,
                static_cast<float>(static_cast<float>(
                    static_cast<signed char>(frame3_direction) * 67) + position_x),
                static_cast<float>(position_y + 57.0), frame3_direction, 1);
            typedef unsigned char (__thiscall *Action410EffectNextSequenceSlot)(Character *);
            register void **action_vtable = *reinterpret_cast<void ***>(this);
            register Action410EffectNextSequenceSlot action_slot =
                reinterpret_cast<Action410EffectNextSequenceSlot>(action_vtable[5]);
            action_slot(this);
            return;
        }
reimu_action410_frame3_done:
        if (frame_timer_value == 0 && frame_index == (aerial ? 5 : 8)) {
                if (aerial)
                    charge_card_gauge(50);
                const float delta_x = static_cast<float>(
                    (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
                const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
                work_short_2 = static_cast<short>(-angle);
                if (work_short_2 < -10)
                    work_short_2 = -10;
                if (work_short_2 > 10)
                    work_short_2 = 10;
                dispatch_character_wave_handle(2);
                consume_spirit(200, 60);
                attack_state.collision_result = 1;
                const float parameters[4] = {static_cast<float>(work_short_2), 10.0f, 1.0f, 0.0f};
                if (!aerial)
                    charge_card_gauge(50);
                spawn_owned_object_via_manager(801,
                    static_cast<float>(static_cast<float>(facing * (aerial ? 62 : 48)) + position_x),
                    static_cast<float>(position_y + (aerial ? 108.0 : 100.0)),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 4);
        }
reimu_action410_after_frame_gates:
        if (sequence_index == 1 && sequence_time >= 25) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (aerial ? 1 : 2)) {
            if (aerial)
                charge_card_gauge(50);
            const float delta_x = static_cast<float>(
                (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
            const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
            work_short_2 = static_cast<short>(-angle);
            if (work_short_2 < -10)
                work_short_2 = -10;
            if (work_short_2 > 10)
                work_short_2 = 10;
            dispatch_character_wave_handle(2);
            consume_spirit(200, 60);
            attack_state.collision_result = 1;
            const float parameters[4] = {static_cast<float>(work_short_2), 10.0f, 1.0f, 1.0f};
            if (!aerial)
                charge_card_gauge(50);
            spawn_owned_object_via_manager(801,
                static_cast<float>(static_cast<float>(facing * (aerial ? 62 : 48)) + position_x),
                static_cast<float>(position_y + (aerial ? 108.0 : 100.0)),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 4);
        }
        return;
    }
        case 412:
        resolve_stage_surface_landing_transition();
        if (input_c == 0)
            work_flag_0 = 0;
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 3) {
            set_action(0);
            return;
        }
        if (sequence_index == 0 && frame_index == 5 && frame_timer == 0) {
            consume_spirit(200, 60);
            attack_state.collision_result = 1;
            charge_card_gauge(50);
            dispatch_character_wave_handle(3);
            float parameters[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(808, position_x, position_y,
                static_cast<unsigned char>(facing), -1, reinterpret_cast<const unsigned *>(parameters), 3);
            parameters[2] = 1.0f;
            spawn_owned_object_via_manager(808, position_x, position_y,
                static_cast<unsigned char>(facing), -1, reinterpret_cast<const unsigned *>(parameters), 3);
        }
        if (sequence_index == 1 && sequence_time > 20)
            next_sequence_block();
        return;
        case 414: {
        const bool aerial = true;
        frame_threshold = 4;
        landing_sequence = 3;
        if (!aerial || sequence_index == landing_sequence)
            resolve_stage_surface_landing_transition();
        if (aerial && ((sequence_index == 0 && frame_index >= 8)
                || (sequence_index == 2 && frame_index >= frame_threshold))) {
            acceleration_y = 0.6f;
            velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(landing_sequence);
                return;
            }
        }
        if (input_c == 0)
            work_flag_0 = 0;
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0
                && sequence_index == 1)
            goto reimu_action414_set_action9_exit;
        if (aerial && sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 3) {
reimu_action414_set_action9_exit:
            set_action(9);
            return;
        }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == (aerial ? frame_threshold : 6) && work_flag_0 != 0) {
                register int frame3_direction =
                    static_cast<unsigned char>(facing);
                emit_effect(62,
                    static_cast<float>(static_cast<float>(
                        static_cast<signed char>(frame3_direction) * 62) + position_x),
                    static_cast<float>(position_y + 108.0), frame3_direction, 1);
                next_sequence_block();
                return;
            }
            if (frame_timer == 0 && frame_index == (aerial ? 5 : 8)) {
                if (aerial)
                    charge_card_gauge(50);
                const float delta_x = static_cast<float>(
                    (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
                const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
                work_short_2 = static_cast<short>(-angle);
                if (work_short_2 < -10)
                    work_short_2 = -10;
                if (work_short_2 > 10)
                    work_short_2 = 10;
                dispatch_character_wave_handle(2);
                consume_spirit(200, 60);
                attack_state.collision_result = 1;
                const float parameters[4] = {static_cast<float>(work_short_2), 10.0f, 1.0f, 0.0f};
                if (!aerial)
                    charge_card_gauge(50);
                spawn_owned_object_via_manager(801,
                    static_cast<float>(static_cast<float>(facing * (aerial ? 62 : 48)) + position_x),
                    static_cast<float>(position_y + (aerial ? 108.0 : 100.0)),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), frame_threshold);
            }
        }
        if (sequence_index == 1 && sequence_time >= 25) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (aerial ? 1 : 2)) {
            if (aerial)
                charge_card_gauge(50);
            const float delta_x = static_cast<float>(
                (static_cast<double>(attack_state.opponent->position_x) - position_x) * facing);
            const short angle = static_cast<short>(static_cast<int>(atan2_degrees(
                static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y), delta_x)));
            work_short_2 = static_cast<short>(-angle);
            if (work_short_2 < -10)
                work_short_2 = -10;
            if (work_short_2 > 10)
                work_short_2 = 10;
            dispatch_character_wave_handle(2);
            consume_spirit(200, 60);
            attack_state.collision_result = 1;
            const float parameters[4] = {static_cast<float>(work_short_2), 10.0f, 1.0f, 1.0f};
            if (!aerial)
                charge_card_gauge(50);
            spawn_owned_object_via_manager(801,
                static_cast<float>(static_cast<float>(facing * (aerial ? 62 : 48)) + position_x),
                static_cast<float>(position_y + (aerial ? 108.0 : 100.0)),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), frame_threshold);
        }
        return;
    }
        case 416: {
        frame_threshold = 4;
        landing_sequence = 3;
        if (sequence_index == landing_sequence)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 0 && frame_index >= frame_threshold)
            goto reimu_action416_gravity_frame_threshold;
        if (sequence_index == 2 && frame_index >= 1)
            goto reimu_action416_gravity;
reimu_action416_common:
        if (input_c == 0)
            work_flag_0 = 0;
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0
                && sequence_index == 1)
            goto reimu_shot_action9_exit;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0
                && sequence_index == 3)
            goto reimu_shot_action9_exit;
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 3 && work_flag_0 != 0) {
                register int frame3_direction =
                    static_cast<unsigned char>(facing);
                emit_effect(62,
                    static_cast<float>(static_cast<float>(
                        static_cast<signed char>(frame3_direction) * 14) + position_x),
                    static_cast<float>(position_y + 197.0), frame3_direction, 1);
                next_sequence_block();
                return;
            }
            goto reimu_action416_frame_threshold_check;
        }
        goto reimu_action416_after_frame_threshold;
reimu_action416_frame_threshold_check:
        if (frame_timer == 0 && frame_index == frame_threshold) {
            velocity_x = -5.0f;
            velocity_y = 6.5f;
            acceleration_y = 0.6f;
            work_float_2 = 45.0f;
            dispatch_character_wave_handle(2);
            consume_spirit(200, 60);
            attack_state.collision_result = 1;
            charge_card_gauge(50);
            const float parameters[4] = {work_float_2, 10.0f, 1.0f, 0.0f};
            spawn_owned_object_via_manager(801,
                static_cast<float>(static_cast<float>(facing * 55) + position_x),
                static_cast<float>(position_y + 80.0),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), frame_threshold);
        }
reimu_action416_after_frame_threshold:
        if (sequence_index == 1 && sequence_time >= 25) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 2 && frame_timer == 0 && frame_index == 1) {
            velocity_x = -5.0f;
            velocity_y = 6.5f;
            acceleration_y = 0.6f;
            work_float_2 = 45.0f;
            dispatch_character_wave_handle(2);
            consume_spirit(200, 60);
            attack_state.collision_result = 1;
            charge_card_gauge(50);
            const float parameters[4] = {work_float_2, 10.0f, 1.0f, 1.0f};
            spawn_owned_object_via_manager(801,
                static_cast<float>(static_cast<float>(facing * 55) + position_x),
                static_cast<float>(position_y + 80.0),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), frame_threshold);
        }
        return;
reimu_action416_gravity_frame_threshold:
reimu_action416_gravity:
        acceleration_y = 0.6f;
        velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            select_sequence(3);
            return;
        }
        goto reimu_action416_common;
    }
        case 418:
        if ((sequence_index == 0 && frame_index <= 2) || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        velocity_y = static_cast<float>(velocity_y - acceleration_y);
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())
                && sequence_index < 2) {
            position_y = stage_surface_height_at_x(this);
            acceleration_y = 0.0f;
            velocity_y = 0.0f;
            select_sequence(2);
        }
        if (sequence_index == 2) {
            velocity_x = static_cast<float>(velocity_x - 2.0);
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_index == 0 && frame_index == 3 && frame_timer == 0) {
            velocity_y = 10.0f;
            acceleration_y = 0.85f;
            dispatch_indexed_event_member(29);
        }
        return;

// Twelve physical500-family bodies and their shared charge/landing exits.
        case 500: {
        const bool aerial = 500 == 502 || 500 == 503
            || 500 == 507 || 500 == 508
            || 500 == 512 || 500 == 513;
        const bool wide = 500 >= 510;
        const bool alternate = 500 >= 505;
        const bool second_input = 500 == 501 || 500 == 503
            || 500 == 506 || 500 == 508
            || 500 == 511 || 500 == 513;
        if (!aerial || sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = wide ? 8 : alternate ? 4 : 0;
        if (sequence_index <= 1 && (second_input ? input_c : input_b) == 0)
            work_flag_0 = 0;
        if (aerial && sequence_index < 5) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (aerial ? 1 : 2)) {
            consume_spirit(200, 120);
            attack_state.collision_result = 1;
            charge_card_gauge(50);
            dispatch_character_wave_handle(wide ? 20 : 4);
            const int x_offset = aerial ? 50 : 114;
            const double y_offset = aerial ? 108.0 : 96.0;
            if (wide) {
                if (work_short_3 == 0) {
                    float parameters[3] = {30.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {45.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -45.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {60.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -60.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            } else if (!alternate) {
                if (work_short_3 == 0) {
                    float parameters[3] = {20.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    for (int angle = 20; angle < 60; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -60; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
                if (work_short_3 == 2) {
                    for (int angle = 20; angle < 80; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -80; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
            } else {
                if (work_short_3 == 0) {
                    float parameters[3] = {10.0f, 23.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 23.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {15.0f, 25.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {20.0f, 26.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 29.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f; parameters[1] = 26.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (aerial && sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
            set_action(9);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(62,
                    aerial ? static_cast<float>(position_x - static_cast<float>(facing * 35))
                           : static_cast<float>(static_cast<float>(facing * 65) + position_x),
                    static_cast<float>(position_y + (aerial ? 135.0 : 55.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case 501: {
        const bool aerial = 501 == 502 || 501 == 503
            || 501 == 507 || 501 == 508
            || 501 == 512 || 501 == 513;
        const bool wide = 501 >= 510;
        const bool alternate = 501 >= 505;
        const bool second_input = 501 == 501 || 501 == 503
            || 501 == 506 || 501 == 508
            || 501 == 511 || 501 == 513;
        if (!aerial || sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = wide ? 8 : alternate ? 4 : 0;
        if (sequence_index <= 1 && (second_input ? input_c : input_b) == 0)
            work_flag_0 = 0;
        if (aerial && sequence_index < 5) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (aerial ? 1 : 2)) {
            consume_spirit(200, 120);
            attack_state.collision_result = 1;
            charge_card_gauge(50);
            dispatch_character_wave_handle(wide ? 20 : 4);
            const int x_offset = aerial ? 50 : 114;
            const double y_offset = aerial ? 108.0 : 96.0;
            if (wide) {
                if (work_short_3 == 0) {
                    float parameters[3] = {30.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {45.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -45.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {60.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -60.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            } else if (!alternate) {
                if (work_short_3 == 0) {
                    float parameters[3] = {20.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    for (int angle = 20; angle < 60; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -60; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
                if (work_short_3 == 2) {
                    for (int angle = 20; angle < 80; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -80; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
            } else {
                if (work_short_3 == 0) {
                    float parameters[3] = {10.0f, 23.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 23.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {15.0f, 25.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {20.0f, 26.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 29.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f; parameters[1] = 26.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (aerial && sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
            set_action(9);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(62,
                    aerial ? static_cast<float>(position_x - static_cast<float>(facing * 35))
                           : static_cast<float>(static_cast<float>(facing * 65) + position_x),
                    static_cast<float>(position_y + (aerial ? 135.0 : 55.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case 502: {
        const bool aerial = 502 == 502 || 502 == 503
            || 502 == 507 || 502 == 508
            || 502 == 512 || 502 == 513;
        const bool wide = 502 >= 510;
        const bool alternate = 502 >= 505;
        const bool second_input = 502 == 501 || 502 == 503
            || 502 == 506 || 502 == 508
            || 502 == 511 || 502 == 513;
        if (!aerial || sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = wide ? 8 : alternate ? 4 : 0;
        if (sequence_index <= 1 && (second_input ? input_c : input_b) == 0)
            work_flag_0 = 0;
        if (aerial && sequence_index < 5) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (aerial ? 1 : 2)) {
            consume_spirit(200, 120);
            attack_state.collision_result = 1;
            charge_card_gauge(50);
            dispatch_character_wave_handle(wide ? 20 : 4);
            const int x_offset = aerial ? 50 : 114;
            const double y_offset = aerial ? 108.0 : 96.0;
            if (wide) {
                if (work_short_3 == 0) {
                    float parameters[3] = {30.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {45.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -45.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {60.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -60.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            } else if (!alternate) {
                if (work_short_3 == 0) {
                    float parameters[3] = {20.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    for (int angle = 20; angle < 60; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -60; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
                if (work_short_3 == 2) {
                    for (int angle = 20; angle < 80; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -80; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
            } else {
                if (work_short_3 == 0) {
                    float parameters[3] = {10.0f, 23.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 23.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {15.0f, 25.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {20.0f, 26.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 29.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f; parameters[1] = 26.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (aerial && sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
            set_action(9);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(62,
                    aerial ? static_cast<float>(position_x - static_cast<float>(facing * 35))
                           : static_cast<float>(static_cast<float>(facing * 65) + position_x),
                    static_cast<float>(position_y + (aerial ? 135.0 : 55.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case 503: {
        const bool aerial = 503 == 502 || 503 == 503
            || 503 == 507 || 503 == 508
            || 503 == 512 || 503 == 513;
        const bool wide = 503 >= 510;
        const bool alternate = 503 >= 505;
        const bool second_input = 503 == 501 || 503 == 503
            || 503 == 506 || 503 == 508
            || 503 == 511 || 503 == 513;
        if (!aerial || sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = wide ? 8 : alternate ? 4 : 0;
        if (sequence_index <= 1 && (second_input ? input_c : input_b) == 0)
            work_flag_0 = 0;
        if (aerial && sequence_index < 5) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (aerial ? 1 : 2)) {
            consume_spirit(200, 120);
            attack_state.collision_result = 1;
            charge_card_gauge(50);
            dispatch_character_wave_handle(wide ? 20 : 4);
            const int x_offset = aerial ? 50 : 114;
            const double y_offset = aerial ? 108.0 : 96.0;
            if (wide) {
                if (work_short_3 == 0) {
                    float parameters[3] = {30.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {45.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -45.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {60.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -60.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            } else if (!alternate) {
                if (work_short_3 == 0) {
                    float parameters[3] = {20.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    for (int angle = 20; angle < 60; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -60; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
                if (work_short_3 == 2) {
                    for (int angle = 20; angle < 80; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -80; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
            } else {
                if (work_short_3 == 0) {
                    float parameters[3] = {10.0f, 23.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 23.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {15.0f, 25.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {20.0f, 26.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 29.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f; parameters[1] = 26.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (aerial && sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
            set_action(9);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(62,
                    aerial ? static_cast<float>(position_x - static_cast<float>(facing * 35))
                           : static_cast<float>(static_cast<float>(facing * 65) + position_x),
                    static_cast<float>(position_y + (aerial ? 135.0 : 55.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case 505: {
        const bool aerial = 505 == 502 || 505 == 503
            || 505 == 507 || 505 == 508
            || 505 == 512 || 505 == 513;
        const bool wide = 505 >= 510;
        const bool alternate = 505 >= 505;
        const bool second_input = 505 == 501 || 505 == 503
            || 505 == 506 || 505 == 508
            || 505 == 511 || 505 == 513;
        if (!aerial || sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = wide ? 8 : alternate ? 4 : 0;
        if (sequence_index <= 1 && (second_input ? input_c : input_b) == 0)
            work_flag_0 = 0;
        if (aerial && sequence_index < 5) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (aerial ? 1 : 2)) {
            consume_spirit(200, 120);
            attack_state.collision_result = 1;
            charge_card_gauge(50);
            dispatch_character_wave_handle(wide ? 20 : 4);
            const int x_offset = aerial ? 50 : 114;
            const double y_offset = aerial ? 108.0 : 96.0;
            if (wide) {
                if (work_short_3 == 0) {
                    float parameters[3] = {30.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {45.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -45.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {60.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -60.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            } else if (!alternate) {
                if (work_short_3 == 0) {
                    float parameters[3] = {20.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    for (int angle = 20; angle < 60; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -60; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
                if (work_short_3 == 2) {
                    for (int angle = 20; angle < 80; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -80; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
            } else {
                if (work_short_3 == 0) {
                    float parameters[3] = {10.0f, 23.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 23.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {15.0f, 25.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {20.0f, 26.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 29.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f; parameters[1] = 26.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (aerial && sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
            set_action(9);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(62,
                    aerial ? static_cast<float>(position_x - static_cast<float>(facing * 35))
                           : static_cast<float>(static_cast<float>(facing * 65) + position_x),
                    static_cast<float>(position_y + (aerial ? 135.0 : 55.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case 506: {
        const bool aerial = 506 == 502 || 506 == 503
            || 506 == 507 || 506 == 508
            || 506 == 512 || 506 == 513;
        const bool wide = 506 >= 510;
        const bool alternate = 506 >= 505;
        const bool second_input = 506 == 501 || 506 == 503
            || 506 == 506 || 506 == 508
            || 506 == 511 || 506 == 513;
        if (!aerial || sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = wide ? 8 : alternate ? 4 : 0;
        if (sequence_index <= 1 && (second_input ? input_c : input_b) == 0)
            work_flag_0 = 0;
        if (aerial && sequence_index < 5) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (aerial ? 1 : 2)) {
            consume_spirit(200, 120);
            attack_state.collision_result = 1;
            charge_card_gauge(50);
            dispatch_character_wave_handle(wide ? 20 : 4);
            const int x_offset = aerial ? 50 : 114;
            const double y_offset = aerial ? 108.0 : 96.0;
            if (wide) {
                if (work_short_3 == 0) {
                    float parameters[3] = {30.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {45.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -45.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {60.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -60.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            } else if (!alternate) {
                if (work_short_3 == 0) {
                    float parameters[3] = {20.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    for (int angle = 20; angle < 60; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -60; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
                if (work_short_3 == 2) {
                    for (int angle = 20; angle < 80; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -80; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
            } else {
                if (work_short_3 == 0) {
                    float parameters[3] = {10.0f, 23.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 23.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {15.0f, 25.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {20.0f, 26.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 29.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f; parameters[1] = 26.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (aerial && sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
            set_action(9);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(62,
                    aerial ? static_cast<float>(position_x - static_cast<float>(facing * 35))
                           : static_cast<float>(static_cast<float>(facing * 65) + position_x),
                    static_cast<float>(position_y + (aerial ? 135.0 : 55.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case 507: {
        const bool aerial = 507 == 502 || 507 == 503
            || 507 == 507 || 507 == 508
            || 507 == 512 || 507 == 513;
        const bool wide = 507 >= 510;
        const bool alternate = 507 >= 505;
        const bool second_input = 507 == 501 || 507 == 503
            || 507 == 506 || 507 == 508
            || 507 == 511 || 507 == 513;
        frame_threshold = 5;
        if (!aerial || sequence_index == frame_threshold)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = wide ? 8 : alternate ? 4 : 0;
        frame_one = 1;
        if (sequence_index <= frame_one && (second_input ? input_c : input_b) == 0)
            work_flag_0 = 0;
        if (aerial && sequence_index < frame_threshold) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (aerial ? frame_one : 2)) {
            consume_spirit(200, 120);
            attack_state.collision_result = 1;
            charge_card_gauge(50);
            dispatch_character_wave_handle(wide ? 20 : 4);
            const int x_offset = aerial ? 50 : 114;
            const double y_offset = aerial ? 108.0 : 96.0;
            if (wide) {
                if (work_short_3 == 0) {
                    float parameters[3] = {30.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {45.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -45.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {60.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -60.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            } else if (!alternate) {
                if (work_short_3 == 0) {
                    float parameters[3] = {20.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    for (int angle = 20; angle < 60; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -60; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
                if (work_short_3 == 2) {
                    for (int angle = 20; angle < 80; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -80; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
            } else {
                if (work_short_3 == 0) {
                    float parameters[3] = {10.0f, 23.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 23.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {15.0f, 25.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {20.0f, 26.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 29.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f; parameters[1] = 26.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (aerial && sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
            set_action(9);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(62,
                    aerial ? static_cast<float>(position_x - static_cast<float>(facing * 35))
                           : static_cast<float>(static_cast<float>(facing * 65) + position_x),
                    static_cast<float>(position_y + (aerial ? 135.0 : 55.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case 508: {
        const bool aerial = 508 == 502 || 508 == 503
            || 508 == 507 || 508 == 508
            || 508 == 512 || 508 == 513;
        const bool wide = 508 >= 510;
        const bool alternate = 508 >= 505;
        const bool second_input = 508 == 501 || 508 == 503
            || 508 == 506 || 508 == 508
            || 508 == 511 || 508 == 513;
        frame_threshold = 5;
        if (!aerial || sequence_index == frame_threshold)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = wide ? 8 : alternate ? 4 : 0;
        frame_one = 1;
        if (sequence_index <= frame_one && (second_input ? input_c : input_b) == 0)
            work_flag_0 = 0;
        if (aerial && sequence_index < frame_threshold) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (aerial ? frame_one : 2)) {
            consume_spirit(200, 120);
            attack_state.collision_result = 1;
            charge_card_gauge(50);
            dispatch_character_wave_handle(wide ? 20 : 4);
            const int x_offset = aerial ? 50 : 114;
            const double y_offset = aerial ? 108.0 : 96.0;
            if (wide) {
                if (work_short_3 == 0) {
                    float parameters[3] = {30.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {45.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -45.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {60.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -60.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            } else if (!alternate) {
                if (work_short_3 == 0) {
                    float parameters[3] = {20.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    for (int angle = 20; angle < 60; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -60; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
                if (work_short_3 == 2) {
                    for (int angle = 20; angle < 80; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -80; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
            } else {
                if (work_short_3 == 0) {
                    float parameters[3] = {10.0f, 23.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 23.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {15.0f, 25.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {20.0f, 26.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 29.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f; parameters[1] = 26.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (aerial && sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
            set_action(9);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(62,
                    aerial ? static_cast<float>(position_x - static_cast<float>(facing * 35))
                           : static_cast<float>(static_cast<float>(facing * 65) + position_x),
                    static_cast<float>(position_y + (aerial ? 135.0 : 55.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case 510: {
        const bool aerial = 510 == 502 || 510 == 503
            || 510 == 507 || 510 == 508
            || 510 == 512 || 510 == 513;
        const bool wide = 510 >= 510;
        const bool alternate = 510 >= 505;
        const bool second_input = 510 == 501 || 510 == 503
            || 510 == 506 || 510 == 508
            || 510 == 511 || 510 == 513;
        if (!aerial || sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = wide ? 8 : alternate ? 4 : 0;
        if (sequence_index <= 1 && (second_input ? input_c : input_b) == 0)
            work_flag_0 = 0;
        if (aerial && sequence_index < 5) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (aerial ? 1 : 2)) {
            consume_spirit(200, 120);
            attack_state.collision_result = 1;
            charge_card_gauge(50);
            dispatch_character_wave_handle(wide ? 20 : 4);
            const int x_offset = aerial ? 50 : 114;
            const double y_offset = aerial ? 108.0 : 96.0;
            if (wide) {
                if (work_short_3 == 0) {
                    float parameters[3] = {30.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {45.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -45.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {60.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -60.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            } else if (!alternate) {
                if (work_short_3 == 0) {
                    float parameters[3] = {20.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    for (int angle = 20; angle < 60; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -60; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
                if (work_short_3 == 2) {
                    for (int angle = 20; angle < 80; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -80; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
            } else {
                if (work_short_3 == 0) {
                    float parameters[3] = {10.0f, 23.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 23.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {15.0f, 25.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {20.0f, 26.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 29.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f; parameters[1] = 26.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (aerial && sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
            set_action(9);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(62,
                    aerial ? static_cast<float>(position_x - static_cast<float>(facing * 35))
                           : static_cast<float>(static_cast<float>(facing * 65) + position_x),
                    static_cast<float>(position_y + (aerial ? 135.0 : 55.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case 511: {
        const bool aerial = 511 == 502 || 511 == 503
            || 511 == 507 || 511 == 508
            || 511 == 512 || 511 == 513;
        const bool wide = 511 >= 510;
        const bool alternate = 511 >= 505;
        const bool second_input = 511 == 501 || 511 == 503
            || 511 == 506 || 511 == 508
            || 511 == 511 || 511 == 513;
        if (!aerial || sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = wide ? 8 : alternate ? 4 : 0;
        if (sequence_index <= 1 && (second_input ? input_c : input_b) == 0)
            work_flag_0 = 0;
        if (aerial && sequence_index < 5) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (aerial ? 1 : 2)) {
            consume_spirit(200, 120);
            attack_state.collision_result = 1;
            charge_card_gauge(50);
            dispatch_character_wave_handle(wide ? 20 : 4);
            const int x_offset = aerial ? 50 : 114;
            const double y_offset = aerial ? 108.0 : 96.0;
            if (wide) {
                if (work_short_3 == 0) {
                    float parameters[3] = {30.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {45.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -45.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {60.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -60.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            } else if (!alternate) {
                if (work_short_3 == 0) {
                    float parameters[3] = {20.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    for (int angle = 20; angle < 60; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -60; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
                if (work_short_3 == 2) {
                    for (int angle = 20; angle < 80; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -80; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
            } else {
                if (work_short_3 == 0) {
                    float parameters[3] = {10.0f, 23.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 23.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {15.0f, 25.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {20.0f, 26.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 29.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f; parameters[1] = 26.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (aerial && sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
            set_action(9);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(62,
                    aerial ? static_cast<float>(position_x - static_cast<float>(facing * 35))
                           : static_cast<float>(static_cast<float>(facing * 65) + position_x),
                    static_cast<float>(position_y + (aerial ? 135.0 : 55.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case 512: {
        const bool aerial = 512 == 502 || 512 == 503
            || 512 == 507 || 512 == 508
            || 512 == 512 || 512 == 513;
        const bool wide = 512 >= 510;
        const bool alternate = 512 >= 505;
        const bool second_input = 512 == 501 || 512 == 503
            || 512 == 506 || 512 == 508
            || 512 == 511 || 512 == 513;
        frame_threshold = 5;
        if (!aerial || sequence_index == frame_threshold)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = wide ? 8 : alternate ? 4 : 0;
        frame_one = 1;
        if (sequence_index <= frame_one && (second_input ? input_c : input_b) == 0)
            work_flag_0 = 0;
        if (aerial && sequence_index < frame_threshold) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (aerial ? frame_one : 2)) {
            consume_spirit(200, 120);
            attack_state.collision_result = 1;
            charge_card_gauge(50);
            dispatch_character_wave_handle(wide ? 20 : 4);
            const int x_offset = aerial ? 50 : 114;
            const double y_offset = aerial ? 108.0 : 96.0;
            if (wide) {
                if (work_short_3 == 0) {
                    float parameters[3] = {30.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {45.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -45.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {60.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -60.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            } else if (!alternate) {
                if (work_short_3 == 0) {
                    float parameters[3] = {20.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    for (int angle = 20; angle < 60; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -60; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
                if (work_short_3 == 2) {
                    for (int angle = 20; angle < 80; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -80; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
            } else {
                if (work_short_3 == 0) {
                    float parameters[3] = {10.0f, 23.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 23.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {15.0f, 25.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {20.0f, 26.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 29.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f; parameters[1] = 26.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (aerial && sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
            set_action(9);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(62,
                    aerial ? static_cast<float>(position_x - static_cast<float>(facing * 35))
                           : static_cast<float>(static_cast<float>(facing * 65) + position_x),
                    static_cast<float>(position_y + (aerial ? 135.0 : 55.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case 513: {
        const bool aerial = 513 == 502 || 513 == 503
            || 513 == 507 || 513 == 508
            || 513 == 512 || 513 == 513;
        const bool wide = 513 >= 510;
        const bool alternate = 513 >= 505;
        const bool second_input = 513 == 501 || 513 == 503
            || 513 == 506 || 513 == 508
            || 513 == 511 || 513 == 513;
        frame_threshold = 5;
        if (!aerial || sequence_index == frame_threshold)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = wide ? 8 : alternate ? 4 : 0;
        frame_one = 1;
        if (sequence_index <= frame_one && (second_input ? input_c : input_b) == 0)
            work_flag_0 = 0;
        if (aerial && sequence_index < frame_threshold) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 2 && frame_timer == 0
                && frame_index == (aerial ? frame_one : 2)) {
            consume_spirit(200, 120);
            attack_state.collision_result = 1;
            charge_card_gauge(50);
            dispatch_character_wave_handle(wide ? 20 : 4);
            const int x_offset = aerial ? 50 : 114;
            const double y_offset = aerial ? 108.0 : 96.0;
            if (wide) {
                if (work_short_3 == 0) {
                    float parameters[3] = {30.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {45.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -45.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {60.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -30.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -60.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(812,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            } else if (!alternate) {
                if (work_short_3 == 0) {
                    float parameters[3] = {20.0f, 15.0f, 0.0f};
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f;
                    parameters[1] = 15.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(810,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    for (int angle = 20; angle < 60; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -60; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
                if (work_short_3 == 2) {
                    for (int angle = 20; angle < 80; angle += 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (int angle = -20; angle > -80; angle -= 20) {
                        float parameters[3] = {static_cast<float>(angle), 15.0f, 0.0f};
                        spawn_owned_object_via_manager(810,
                            static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                            static_cast<float>(position_y + y_offset),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                }
            } else {
                if (work_short_3 == 0) {
                    float parameters[3] = {10.0f, 23.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 23.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 1) {
                    float parameters[3] = {15.0f, 25.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -5.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -15.0f; parameters[1] = 25.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (work_short_3 == 2) {
                    float parameters[3] = {20.0f, 26.0f, 0.0f};
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = 0.0f; parameters[1] = 29.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -10.0f; parameters[1] = 27.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    parameters[0] = -20.0f; parameters[1] = 26.0f; parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(811,
                        static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                        static_cast<float>(position_y + y_offset),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (aerial && sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
            set_action(9);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time > 20 && work_short_3 == 0) {
                work_short_3 = 1;
                emit_effect(62,
                    aerial ? static_cast<float>(position_x - static_cast<float>(facing * 35))
                           : static_cast<float>(static_cast<float>(facing * 65) + position_x),
                    static_cast<float>(position_y + (aerial ? 135.0 : 55.0)),
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time > 60) {
                work_short_3 = 2;
                work_flag_0 = 0;
            }
            if (work_flag_0 == 0)
                next_sequence_block();
        }
        if (sequence_index == 3 && sequence_time > (work_short_3 + 1) * 10)
            next_sequence_block();
        return;
    }

// Mid-table trajectories and attack_state.opponent-relative objects; no callable boundary.
        case 520: {
        const bool aerial = 520 == 522 || 520 == 523;
        const bool fast = 520 == 521 || 520 == 523;
        if (!aerial || sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        if (aerial && sequence_index < 5) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 3 && sequence_time == 0) {
            consume_spirit(200, 120);
            attack_state.collision_result = 1;
            charge_card_gauge(50);
            const int x_offset = aerial ? 43 : 114;
            const double y_offset = aerial ? 107.0 : 96.0;
            float parameters[3] = {0.0f, fast ? 25.0f : 12.0f, 0.0f};
            spawn_owned_object_via_manager(815,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            parameters[0] = atan2_degrees(135.0f, fast ? 330.0f : 135.0f);
            float shot_speed = static_cast<float>(sqrt_float_value(fast ? 128500.0f : 37825.0f) / 15.0);
            parameters[1] = shot_speed;
            parameters[2] = 2.0f;
            spawn_owned_object_via_manager(815,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            parameters[0] = atan2_degrees(-135.0f, fast ? 330.0f : 135.0f);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(815,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            parameters[0] = atan2_degrees(-115.0f, fast ? 420.0f : 225.0f);
            shot_speed = static_cast<float>(sqrt_float_value(fast ? 190800.0f : 65025.0f) / 15.0);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(815,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            parameters[0] = atan2_degrees(115.0f, fast ? 420.0f : 225.0f);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(815,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            dispatch_character_wave_handle(21);
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (aerial && sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
            set_action(9);
            return;
        }
        if (sequence_index == 1 && sequence_time > 0)
            next_sequence_block();
        return;
    }
        case 521: {
        const bool aerial = 521 == 522 || 521 == 523;
        const bool fast = 521 == 521 || 521 == 523;
        if (!aerial || sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        if (aerial && sequence_index < 5) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 3 && sequence_time == 0) {
            consume_spirit(200, 120);
            attack_state.collision_result = 1;
            charge_card_gauge(50);
            const int x_offset = aerial ? 43 : 114;
            const double y_offset = aerial ? 107.0 : 96.0;
            float parameters[3] = {0.0f, fast ? 25.0f : 12.0f, 0.0f};
            spawn_owned_object_via_manager(815,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            parameters[0] = atan2_degrees(135.0f, fast ? 330.0f : 135.0f);
            float shot_speed = static_cast<float>(sqrt_float_value(fast ? 128500.0f : 37825.0f) / 15.0);
            parameters[1] = shot_speed;
            parameters[2] = 2.0f;
            spawn_owned_object_via_manager(815,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            parameters[0] = atan2_degrees(-135.0f, fast ? 330.0f : 135.0f);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(815,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            parameters[0] = atan2_degrees(-115.0f, fast ? 420.0f : 225.0f);
            shot_speed = static_cast<float>(sqrt_float_value(fast ? 190800.0f : 65025.0f) / 15.0);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(815,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            parameters[0] = atan2_degrees(115.0f, fast ? 420.0f : 225.0f);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(815,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            dispatch_character_wave_handle(21);
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (aerial && sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
            set_action(9);
            return;
        }
        if (sequence_index == 1 && sequence_time > 0)
            next_sequence_block();
        return;
    }
        case 522: {
        const bool aerial = 522 == 522 || 522 == 523;
        const bool fast = 522 == 521 || 522 == 523;
        if (!aerial || sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        if (aerial && sequence_index < 5) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 3 && sequence_time == 0) {
            consume_spirit(200, 120);
            attack_state.collision_result = 1;
            charge_card_gauge(50);
            const int x_offset = aerial ? 43 : 114;
            const double y_offset = aerial ? 107.0 : 96.0;
            float parameters[3] = {0.0f, fast ? 25.0f : 12.0f, 0.0f};
            spawn_owned_object_via_manager(815,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            parameters[0] = atan2_degrees(135.0f, fast ? 330.0f : 135.0f);
            float shot_speed = static_cast<float>(sqrt_float_value(fast ? 128500.0f : 37825.0f) / 15.0);
            parameters[1] = shot_speed;
            parameters[2] = 2.0f;
            spawn_owned_object_via_manager(815,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            parameters[0] = atan2_degrees(-135.0f, fast ? 330.0f : 135.0f);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(815,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            parameters[0] = atan2_degrees(-115.0f, fast ? 420.0f : 225.0f);
            shot_speed = static_cast<float>(sqrt_float_value(fast ? 190800.0f : 65025.0f) / 15.0);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(815,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            parameters[0] = atan2_degrees(115.0f, fast ? 420.0f : 225.0f);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(815,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            dispatch_character_wave_handle(21);
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (aerial && sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
            set_action(9);
            return;
        }
        if (sequence_index == 1 && sequence_time > 0)
            next_sequence_block();
        return;
    }
        case 523: {
        const bool aerial = 523 == 522 || 523 == 523;
        const bool fast = 523 == 521 || 523 == 523;
        if (!aerial || sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        if (aerial && sequence_index < 5) {
            if (sequence_index == 4) {
                acceleration_y = 0.6f;
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.6f));
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 3 && sequence_time == 0) {
            consume_spirit(200, 120);
            attack_state.collision_result = 1;
            charge_card_gauge(50);
            const int x_offset = aerial ? 43 : 114;
            const double y_offset = aerial ? 107.0 : 96.0;
            float parameters[3] = {0.0f, fast ? 25.0f : 12.0f, 0.0f};
            spawn_owned_object_via_manager(815,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            parameters[0] = atan2_degrees(135.0f, fast ? 330.0f : 135.0f);
            float shot_speed = static_cast<float>(sqrt_float_value(fast ? 128500.0f : 37825.0f) / 15.0);
            parameters[1] = shot_speed;
            parameters[2] = 2.0f;
            spawn_owned_object_via_manager(815,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            parameters[0] = atan2_degrees(-135.0f, fast ? 330.0f : 135.0f);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(815,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            parameters[0] = atan2_degrees(-115.0f, fast ? 420.0f : 225.0f);
            shot_speed = static_cast<float>(sqrt_float_value(fast ? 190800.0f : 65025.0f) / 15.0);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(815,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            parameters[0] = atan2_degrees(115.0f, fast ? 420.0f : 225.0f);
            parameters[1] = shot_speed;
            spawn_owned_object_via_manager(815,
                static_cast<float>(static_cast<float>(facing * x_offset) + position_x),
                static_cast<float>(position_y + y_offset),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            dispatch_character_wave_handle(21);
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (aerial && sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 5) {
            set_action(9);
            return;
        }
        if (sequence_index == 1 && sequence_time > 0)
            next_sequence_block();
        return;
    }
        case 525:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 5;
        if ((sequence_index == 1 && sequence_time > 10)
                || (sequence_index == 2 && sequence_time > 50)) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 7) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            attack_state.collision_result = 1;
            float parameters[3];
            if (525 == 525) {
                parameters[0] = 0.0f;
                parameters[1] = 0.0f;
                parameters[2] = 0.0f;
                spawn_owned_object_via_manager(816,
                    static_cast<float>(attack_state.opponent->position_x - static_cast<float>(facing * 50)),
                    static_cast<float>(attack_state.opponent->position_y + 125.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                spawn_owned_object_via_manager(816,
                    static_cast<float>(static_cast<float>(facing * 50) + attack_state.opponent->position_x),
                    static_cast<float>(attack_state.opponent->position_y + 125.0),
                    static_cast<unsigned char>(-facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            }
            if (525 == 526 || skill_levels[5] >= 4) {
                parameters[0] = 90.0f;
                parameters[1] = 30.0f;
                parameters[2] = 4.0f;
                spawn_owned_object_via_manager(816, attack_state.opponent->position_x,
                    static_cast<float>(attack_state.opponent->position_y + 50.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                parameters[0] = -90.0f;
                spawn_owned_object_via_manager(816, attack_state.opponent->position_x,
                    static_cast<float>(attack_state.opponent->position_y + 150.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            }
            if (525 == 526 && skill_levels[5] >= 4) {
                parameters[0] = 0.0f;
                parameters[1] = 0.0f;
                parameters[2] = 0.0f;
                spawn_owned_object_via_manager(816,
                    static_cast<float>(attack_state.opponent->position_x - static_cast<float>(facing * 50)),
                    static_cast<float>(attack_state.opponent->position_y + 125.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                spawn_owned_object_via_manager(816,
                    static_cast<float>(static_cast<float>(facing * 50) + attack_state.opponent->position_x),
                    static_cast<float>(attack_state.opponent->position_y + 125.0),
                    static_cast<unsigned char>(-facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            }
            dispatch_character_wave_handle(5);
        }
        return;
        case 526:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 5;
        if ((sequence_index == 1 && sequence_time > 10)
                || (sequence_index == 2 && sequence_time > 50)) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 7) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            attack_state.collision_result = 1;
            float parameters[3];
            if (526 == 525) {
                parameters[0] = 0.0f;
                parameters[1] = 0.0f;
                parameters[2] = 0.0f;
                spawn_owned_object_via_manager(816,
                    static_cast<float>(attack_state.opponent->position_x - static_cast<float>(facing * 50)),
                    static_cast<float>(attack_state.opponent->position_y + 125.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                spawn_owned_object_via_manager(816,
                    static_cast<float>(static_cast<float>(facing * 50) + attack_state.opponent->position_x),
                    static_cast<float>(attack_state.opponent->position_y + 125.0),
                    static_cast<unsigned char>(-facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            }
            if (526 == 526 || skill_levels[5] >= 4) {
                parameters[0] = 90.0f;
                parameters[1] = 30.0f;
                parameters[2] = 4.0f;
                spawn_owned_object_via_manager(816, attack_state.opponent->position_x,
                    static_cast<float>(attack_state.opponent->position_y + 50.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                parameters[0] = -90.0f;
                spawn_owned_object_via_manager(816, attack_state.opponent->position_x,
                    static_cast<float>(attack_state.opponent->position_y + 150.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            }
            if (526 == 526 && skill_levels[5] >= 4) {
                parameters[0] = 0.0f;
                parameters[1] = 0.0f;
                parameters[2] = 0.0f;
                spawn_owned_object_via_manager(816,
                    static_cast<float>(attack_state.opponent->position_x - static_cast<float>(facing * 50)),
                    static_cast<float>(attack_state.opponent->position_y + 125.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                spawn_owned_object_via_manager(816,
                    static_cast<float>(static_cast<float>(facing * 50) + attack_state.opponent->position_x),
                    static_cast<float>(attack_state.opponent->position_y + 125.0),
                    static_cast<unsigned char>(-facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            }
            dispatch_character_wave_handle(5);
        }
        return;
        case 530:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 9;
        if (sequence_index == 1 && sequence_time >= 18) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(530 == 530 ? 0 : 2);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            attack_state.collision_result = 1;
            const float parameters[3] = {0.0f, 530 == 530 ? 0.0f : 20.0f,
                530 == 530 ? 0.0f : 9.0f};
            spawn_owned_object_via_manager(817,
                static_cast<float>(static_cast<float>(facing * (530 == 530 ? 10 : 50)) + position_x),
                static_cast<float>(position_y - 10.0),
                static_cast<unsigned char>(facing), -1, reinterpret_cast<const unsigned *>(parameters), 3);
            dispatch_character_wave_handle(15);
        }
        return;

// Mid-table disappearance, movement and fan trajectories; no callable boundary.
        case 531:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 9;
        if (sequence_index == 1 && sequence_time >= 18) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(531 == 530 ? 0 : 2);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            attack_state.collision_result = 1;
            const float parameters[3] = {0.0f, 531 == 530 ? 0.0f : 20.0f,
                531 == 530 ? 0.0f : 9.0f};
            spawn_owned_object_via_manager(817,
                static_cast<float>(static_cast<float>(facing * (531 == 530 ? 10 : 50)) + position_x),
                static_cast<float>(position_y - 10.0),
                static_cast<unsigned char>(facing), -1, reinterpret_cast<const unsigned *>(parameters), 3);
            dispatch_character_wave_handle(15);
        }
        return;

// Mid-table disappearance, movement and fan trajectories; no callable boundary.
        case 540: {
        const bool fan = 540 == 545 || 540 == 546;
        if ((540 == 540 && sequence_index == 4)
                || (540 == 541 && sequence_index >= 3 && sequence_index <= 5)
                || (fan && sequence_index == 6))
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = fan ? 6 : 2;
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 4) {
                center_x = 0.0f;
                center_y = 100.0f;
                scale_x = 1.0f;
                scale_y = 1.0f;
                color_alpha = 255;
                color_red = 255;
                color_green = 255;
                color_blue = 255;
                dispatch_character_wave_handle(6);
            }
            if (frame_index > 3) {
                if (scale_x > 0.0f) {
                    scale_x = static_cast<float>(scale_x - static_cast<double>(0.1f));
                    scale_y = static_cast<float>(scale_y + static_cast<double>(0.2f));
                }
                if (color_alpha > 25)
                    color_alpha = static_cast<unsigned char>(color_alpha - 25);
            }
        }
        if (sequence_index == 2) {
            if (540 == 541)
                velocity_y = static_cast<float>(velocity_y - 1.0);
            if (540 == 541 || frame_index < 5) {
                if (scale_x < 1.0f) {
                    scale_x = static_cast<float>(scale_x + static_cast<double>(0.1f));
                    scale_y = static_cast<float>(scale_y - static_cast<double>(0.2f));
                    color_alpha = static_cast<unsigned char>(color_alpha + 25);
                } else {
                    scale_x = 1.0f;
                    scale_y = 1.0f;
                    color_alpha = 255;
                }
            }
            if (540 == 540 && frame_index < 7)
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.7f));
            if (540 == 541
                    && static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                scale_x = 1.0f;
                scale_y = 1.0f;
                color_alpha = 255;
                position_y = stage_surface_height_at_x(this);
                velocity_y = 0.0f;
                select_sequence(3);
            }
        }
        if (540 == 540 && sequence_index == 3
                && static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            next_sequence_block();
            return;
        }
        if (540 == 541) {
            if (sequence_index == 3) {
                if (attack_state.collision_result != 0) {
                    work_short_2 = static_cast<short>(work_short_2 + 1);
                    if (work_short_2 > 5) {
                        attack_state.collision_result = 0;
                        work_short_2 = 0;
                    }
                }
                if (sequence_time > 15) {
                    next_sequence_block();
                    attack_state.remaining_hits = 1;
                }
            }
            if (sequence_index == 4 && attack_state.collision_result != 0) {
                work_short_2 = static_cast<short>(work_short_2 + 1);
                if (work_short_2 > 5) {
                    attack_state.collision_result = 0;
                    work_short_2 = 0;
                }
            }
            if (sequence_index > 3) {
                velocity_x = static_cast<float>(velocity_x - static_cast<double>(0.8f));
                if (velocity_x < 0.0f)
                    velocity_x = 0.0f;
            }
        }
        if (fan) {
            if (sequence_index >= 2 && sequence_index <= 5) {
                velocity_y -= acceleration_y;
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    position_y = stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    select_sequence(6);
                    return;
                }
            }
            if (sequence_index == 3 && sequence_time >= 8) {
                next_sequence_block();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (540 == 540) {
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 2) {
                consume_spirit(200, 120);
                position_x = static_cast<float>(attack_state.opponent->position_x - facing * 180);
                position_y = 200.0f;
                velocity_x = 6.0f;
                velocity_y = 8.0f;
                dispatch_character_wave_handle(6);
            }
            if (sequence_index == 2 && frame_index == 7 && frame_timer == 0) {
                velocity_x = 7.5f;
                velocity_y = -24.0f;
                charge_card_gauge(50);
            }
        } else if (540 == 541) {
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 1) {
                consume_spirit(200, 120);
                position_x = static_cast<float>(facing * 100 + position_x);
                position_y = 50.0f;
                velocity_x = 15.0f;
                velocity_y = 6.0f;
                dispatch_character_wave_handle(6);
                charge_card_gauge(50);
            }
        } else {
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 2) {
                consume_spirit(200, 120);
                if (540 == 546)
                    position_x = static_cast<float>(position_x - facing * 320);
                position_y = static_cast<float>(position_y + 100.0);
                if (position_y > 350.0f)
                    position_y = 350.0f;
                velocity_x = 540 == 546 ? -5.0f : 5.0f;
                velocity_y = 15.0f;
                acceleration_y = 0.5f;
                dispatch_character_wave_handle(6);
                const float parameters[3] = {0.0f, 0.0f, 3.0f};
                spawn_owned_object_via_manager(821, position_x, static_cast<float>(position_y + 100.0),
                    static_cast<unsigned char>(facing), -1, reinterpret_cast<const unsigned *>(parameters), 3);
            }
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 3) {
                dispatch_character_wave_handle(14);
                charge_card_gauge(50);
                float parameters[3];
                for (int i = 0; i <= 5; ++i) {
                    if (skill_levels[6] >= 4 && i <= 4) {
                        parameters[0] = static_cast<float>(540 == 546 ? 35.5 - i * 9.0 : i * 9.0 + 34.5);
                        parameters[1] = 22.0f;
                        parameters[2] = 0.0f;
                        spawn_owned_object_via_manager(821,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                * static_cast<float>(facing * 50) + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                * 50.0 + position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    parameters[0] = static_cast<float>(540 == 546 ? 40.0 - i * 9.0 : i * 9.0 + 30.0);
                    parameters[1] = 25.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(821,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                            * static_cast<float>(facing * 50) + position_x),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                            * 50.0 + position_y + 100.0),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                parameters[0] = 0.0f;
                parameters[1] = 0.0f;
                parameters[2] = 4.0f;
                spawn_owned_object_via_manager(821, position_x, static_cast<float>(position_y + 100.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                attack_state.collision_result = 1;
            }
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 5) {
                if (540 == 546)
                    goto reimu_shot_action9_exit;
                set_action(9);
            }
        }
        return;
    }

// Shared550/551 body and direct560, ending before the high-table selector.
        case 541: {
        const bool fan = 541 == 545 || 541 == 546;
        if ((541 == 540 && sequence_index == 4)
                || (541 == 541 && (sequence_index == 3 || sequence_index == 4 || sequence_index == 5))
                || (fan && sequence_index == 6))
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = fan ? 6 : 2;
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 4) {
                center_x = 0.0f;
                center_y = 100.0f;
                scale_x = 1.0f;
                scale_y = 1.0f;
                color_alpha = 255;
                color_red = 255;
                color_green = 255;
                color_blue = 255;
                dispatch_character_wave_handle(6);
            }
            if (frame_index > 3) {
                if (scale_x > 0.0f) {
                    scale_x = static_cast<float>(scale_x - static_cast<double>(0.1f));
                    scale_y = static_cast<float>(scale_y + static_cast<double>(0.2f));
                }
                if (color_alpha > 25)
                    color_alpha = static_cast<unsigned char>(color_alpha - 25);
            }
        }
        if (sequence_index == 2) {
            if (541 == 541)
                velocity_y = static_cast<float>(velocity_y - 1.0);
            if (541 == 541 || frame_index < 5) {
                if (scale_x < 1.0f) {
                    scale_x = static_cast<float>(scale_x + static_cast<double>(0.1f));
                    scale_y = static_cast<float>(scale_y - static_cast<double>(0.2f));
                    color_alpha = static_cast<unsigned char>(color_alpha + 25);
                } else {
                    scale_x = 1.0f;
                    scale_y = 1.0f;
                    color_alpha = 255;
                }
            }
            if (541 == 540 && frame_index < 7)
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.7f));
            if (541 == 541
                    && static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                scale_x = 1.0f;
                scale_y = 1.0f;
                color_alpha = 255;
                position_y = stage_surface_height_at_x(this);
                velocity_y = 0.0f;
                select_sequence(3);
            }
        }
        if (541 == 540 && sequence_index == 3
                && static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            next_sequence_block();
            return;
        }
        if (541 == 541) {
            if (sequence_index == 3) {
                if (attack_state.collision_result != 0) {
                    work_short_2 = static_cast<short>(work_short_2 + 1);
                    if (work_short_2 > 5) {
                        attack_state.collision_result = 0;
                        work_short_2 = 0;
                    }
                }
                if (sequence_time > 15) {
                    next_sequence_block();
                    attack_state.remaining_hits = 1;
                }
            }
            if (sequence_index == 4 && attack_state.collision_result != 0) {
                work_short_2 = static_cast<short>(work_short_2 + 1);
                if (work_short_2 > 5) {
                    attack_state.collision_result = 0;
                    work_short_2 = 0;
                }
            }
            if (sequence_index > 3) {
                velocity_x = static_cast<float>(velocity_x - static_cast<double>(0.8f));
                if (velocity_x < 0.0f)
                    velocity_x = 0.0f;
            }
        }
        if (fan) {
            if (sequence_index >= 2 && sequence_index <= 5) {
                velocity_y -= acceleration_y;
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    position_y = stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    select_sequence(6);
                    return;
                }
            }
            if (sequence_index == 3 && sequence_time >= 8) {
                next_sequence_block();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (541 == 540) {
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 2) {
                consume_spirit(200, 120);
                position_x = static_cast<float>(attack_state.opponent->position_x - facing * 180);
                position_y = 200.0f;
                velocity_x = 6.0f;
                velocity_y = 8.0f;
                dispatch_character_wave_handle(6);
            }
            if (sequence_index == 2 && frame_index == 7 && frame_timer == 0) {
                velocity_x = 7.5f;
                velocity_y = -24.0f;
                charge_card_gauge(50);
            }
        } else if (541 == 541) {
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 1) {
                consume_spirit(200, 120);
                position_x = static_cast<float>(facing * 100 + position_x);
                position_y = 50.0f;
                velocity_x = 15.0f;
                velocity_y = 6.0f;
                dispatch_character_wave_handle(6);
                charge_card_gauge(50);
            }
        } else {
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 2) {
                consume_spirit(200, 120);
                if (541 == 546)
                    position_x = static_cast<float>(position_x - facing * 320);
                position_y = static_cast<float>(position_y + 100.0);
                if (position_y > 350.0f)
                    position_y = 350.0f;
                velocity_x = 541 == 546 ? -5.0f : 5.0f;
                velocity_y = 15.0f;
                acceleration_y = 0.5f;
                dispatch_character_wave_handle(6);
                const float parameters[3] = {0.0f, 0.0f, 3.0f};
                spawn_owned_object_via_manager(821, position_x, static_cast<float>(position_y + 100.0),
                    static_cast<unsigned char>(facing), -1, reinterpret_cast<const unsigned *>(parameters), 3);
            }
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 3) {
                dispatch_character_wave_handle(14);
                charge_card_gauge(50);
                float parameters[3];
                for (int i = 0; i <= 5; ++i) {
                    if (skill_levels[6] >= 4 && i <= 4) {
                        parameters[0] = static_cast<float>(541 == 546 ? 35.5 - i * 9.0 : i * 9.0 + 34.5);
                        parameters[1] = 22.0f;
                        parameters[2] = 0.0f;
                        spawn_owned_object_via_manager(821,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                * static_cast<float>(facing * 50) + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                * 50.0 + position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    parameters[0] = static_cast<float>(541 == 546 ? 40.0 - i * 9.0 : i * 9.0 + 30.0);
                    parameters[1] = 25.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(821,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                            * static_cast<float>(facing * 50) + position_x),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                            * 50.0 + position_y + 100.0),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                parameters[0] = 0.0f;
                parameters[1] = 0.0f;
                parameters[2] = 4.0f;
                spawn_owned_object_via_manager(821, position_x, static_cast<float>(position_y + 100.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                attack_state.collision_result = 1;
            }
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 5) {
                if (541 == 546)
                    goto reimu_shot_action9_exit;
                set_action(9);
            }
        }
        return;
    }

// Shared550/551 body and direct560, ending before the high-table selector.
        case 545: {
        const bool fan = 545 == 545 || 545 == 546;
        if ((545 == 540 && sequence_index == 4)
                || (545 == 541 && sequence_index >= 3 && sequence_index <= 5)
                || (fan && sequence_index == 6))
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = fan ? 6 : 2;
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 4) {
                center_x = 0.0f;
                center_y = 100.0f;
                scale_x = 1.0f;
                scale_y = 1.0f;
                color_alpha = 255;
                color_red = 255;
                color_green = 255;
                color_blue = 255;
                dispatch_character_wave_handle(6);
            }
            if (frame_index > 3) {
                if (scale_x > 0.0f) {
                    scale_x = static_cast<float>(scale_x - static_cast<double>(0.1f));
                    scale_y = static_cast<float>(scale_y + static_cast<double>(0.2f));
                }
                if (color_alpha > 25)
                    color_alpha = static_cast<unsigned char>(color_alpha - 25);
            }
        }
        if (sequence_index == 2) {
            if (545 == 541)
                velocity_y = static_cast<float>(velocity_y - 1.0);
            if (545 == 541 || frame_index < 5) {
                if (scale_x < 1.0f) {
                    scale_x = static_cast<float>(scale_x + static_cast<double>(0.1f));
                    scale_y = static_cast<float>(scale_y - static_cast<double>(0.2f));
                    color_alpha = static_cast<unsigned char>(color_alpha + 25);
                } else {
                    scale_x = 1.0f;
                    scale_y = 1.0f;
                    color_alpha = 255;
                }
            }
            if (545 == 540 && frame_index < 7)
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.7f));
            if (545 == 541
                    && static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                scale_x = 1.0f;
                scale_y = 1.0f;
                color_alpha = 255;
                position_y = stage_surface_height_at_x(this);
                velocity_y = 0.0f;
                select_sequence(3);
            }
        }
        if (545 == 540 && sequence_index == 3
                && static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            next_sequence_block();
            return;
        }
        if (545 == 541) {
            if (sequence_index == 3) {
                if (attack_state.collision_result != 0) {
                    work_short_2 = static_cast<short>(work_short_2 + 1);
                    if (work_short_2 > 5) {
                        attack_state.collision_result = 0;
                        work_short_2 = 0;
                    }
                }
                if (sequence_time > 15) {
                    next_sequence_block();
                    attack_state.remaining_hits = 1;
                }
            }
            if (sequence_index == 4 && attack_state.collision_result != 0) {
                work_short_2 = static_cast<short>(work_short_2 + 1);
                if (work_short_2 > 5) {
                    attack_state.collision_result = 0;
                    work_short_2 = 0;
                }
            }
            if (sequence_index > 3) {
                velocity_x = static_cast<float>(velocity_x - static_cast<double>(0.8f));
                if (velocity_x < 0.0f)
                    velocity_x = 0.0f;
            }
        }
        if (fan) {
            if (sequence_index >= 2 && sequence_index <= 5) {
                velocity_y -= acceleration_y;
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    position_y = stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    select_sequence(6);
                    return;
                }
            }
            if (sequence_index == 3 && sequence_time >= 8) {
                next_sequence_block();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (545 == 540) {
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 2) {
                consume_spirit(200, 120);
                position_x = static_cast<float>(attack_state.opponent->position_x - facing * 180);
                position_y = 200.0f;
                velocity_x = 6.0f;
                velocity_y = 8.0f;
                dispatch_character_wave_handle(6);
            }
            if (sequence_index == 2 && frame_index == 7 && frame_timer == 0) {
                velocity_x = 7.5f;
                velocity_y = -24.0f;
                charge_card_gauge(50);
            }
        } else if (545 == 541) {
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 1) {
                consume_spirit(200, 120);
                position_x = static_cast<float>(facing * 100 + position_x);
                position_y = 50.0f;
                velocity_x = 15.0f;
                velocity_y = 6.0f;
                dispatch_character_wave_handle(6);
                charge_card_gauge(50);
            }
        } else {
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 2) {
                consume_spirit(200, 120);
                if (545 == 546)
                    position_x = static_cast<float>(position_x - facing * 320);
                position_y = static_cast<float>(position_y + 100.0);
                if (position_y > 350.0f)
                    position_y = 350.0f;
                velocity_x = 545 == 546 ? -5.0f : 5.0f;
                velocity_y = 15.0f;
                acceleration_y = 0.5f;
                dispatch_character_wave_handle(6);
                const float parameters[3] = {0.0f, 0.0f, 3.0f};
                spawn_owned_object_via_manager(821, position_x, static_cast<float>(position_y + 100.0),
                    static_cast<unsigned char>(facing), -1, reinterpret_cast<const unsigned *>(parameters), 3);
            }
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 3) {
                dispatch_character_wave_handle(14);
                charge_card_gauge(50);
                float parameters[3];
                for (int i = 0; i <= 5; ++i) {
                    if (skill_levels[6] >= 4 && i <= 4) {
                        parameters[0] = static_cast<float>(545 == 546 ? 35.5 - i * 9.0 : i * 9.0 + 34.5);
                        parameters[1] = 22.0f;
                        parameters[2] = 0.0f;
                        spawn_owned_object_via_manager(821,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                * static_cast<float>(facing * 50) + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                * 50.0 + position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    parameters[0] = static_cast<float>(545 == 546 ? 40.0 - i * 9.0 : i * 9.0 + 30.0);
                    parameters[1] = 25.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(821,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                            * static_cast<float>(facing * 50) + position_x),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                            * 50.0 + position_y + 100.0),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                parameters[0] = 0.0f;
                parameters[1] = 0.0f;
                parameters[2] = 4.0f;
                spawn_owned_object_via_manager(821, position_x, static_cast<float>(position_y + 100.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                attack_state.collision_result = 1;
            }
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 5) {
                if (545 == 546)
                    goto reimu_shot_action9_exit;
                set_action(9);
            }
        }
        return;
    }

// Shared550/551 body and direct560, ending before the high-table selector.
        case 546: {
        const bool fan = 546 == 545 || 546 == 546;
        if ((546 == 540 && sequence_index == 4)
                || (546 == 541 && sequence_index >= 3 && sequence_index <= 5)
                || (fan && sequence_index == 6))
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = fan ? 6 : 2;
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 4) {
                center_x = 0.0f;
                center_y = 100.0f;
                scale_x = 1.0f;
                scale_y = 1.0f;
                color_alpha = 255;
                color_red = 255;
                color_green = 255;
                color_blue = 255;
                dispatch_character_wave_handle(6);
            }
            if (frame_index > 3) {
                if (scale_x > 0.0f) {
                    scale_x = static_cast<float>(scale_x - static_cast<double>(0.1f));
                    scale_y = static_cast<float>(scale_y + static_cast<double>(0.2f));
                }
                if (color_alpha > 25)
                    color_alpha = static_cast<unsigned char>(color_alpha - 25);
            }
        }
        if (sequence_index == 2) {
            if (546 == 541)
                velocity_y = static_cast<float>(velocity_y - 1.0);
            if (546 == 541 || frame_index < 5) {
                if (scale_x < 1.0f) {
                    scale_x = static_cast<float>(scale_x + static_cast<double>(0.1f));
                    scale_y = static_cast<float>(scale_y - static_cast<double>(0.2f));
                    color_alpha = static_cast<unsigned char>(color_alpha + 25);
                } else {
                    scale_x = 1.0f;
                    scale_y = 1.0f;
                    color_alpha = 255;
                }
            }
            if (546 == 540 && frame_index < 7)
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.7f));
            if (546 == 541
                    && static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                scale_x = 1.0f;
                scale_y = 1.0f;
                color_alpha = 255;
                position_y = stage_surface_height_at_x(this);
                velocity_y = 0.0f;
                select_sequence(3);
            }
        }
        if (546 == 540 && sequence_index == 3
                && static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            next_sequence_block();
            return;
        }
        if (546 == 541) {
            if (sequence_index == 3) {
                if (attack_state.collision_result != 0) {
                    work_short_2 = static_cast<short>(work_short_2 + 1);
                    if (work_short_2 > 5) {
                        attack_state.collision_result = 0;
                        work_short_2 = 0;
                    }
                }
                if (sequence_time > 15) {
                    next_sequence_block();
                    attack_state.remaining_hits = 1;
                }
            }
            if (sequence_index == 4 && attack_state.collision_result != 0) {
                work_short_2 = static_cast<short>(work_short_2 + 1);
                if (work_short_2 > 5) {
                    attack_state.collision_result = 0;
                    work_short_2 = 0;
                }
            }
            if (sequence_index > 3) {
                velocity_x = static_cast<float>(velocity_x - static_cast<double>(0.8f));
                if (velocity_x < 0.0f)
                    velocity_x = 0.0f;
            }
        }
        if (fan) {
            if (sequence_index >= 2 && sequence_index <= 5) {
                velocity_y -= acceleration_y;
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    position_y = stage_surface_height_at_x(this);
                    zero_velocity_acceleration();
                    select_sequence(6);
                    return;
                }
            }
            if (sequence_index == 3 && sequence_time >= 8) {
                next_sequence_block();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (546 == 540) {
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 2) {
                consume_spirit(200, 120);
                position_x = static_cast<float>(attack_state.opponent->position_x - facing * 180);
                position_y = 200.0f;
                velocity_x = 6.0f;
                velocity_y = 8.0f;
                dispatch_character_wave_handle(6);
            }
            if (sequence_index == 2 && frame_index == 7 && frame_timer == 0) {
                velocity_x = 7.5f;
                velocity_y = -24.0f;
                charge_card_gauge(50);
            }
        } else if (546 == 541) {
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 1) {
                consume_spirit(200, 120);
                position_x = static_cast<float>(facing * 100 + position_x);
                position_y = 50.0f;
                velocity_x = 15.0f;
                velocity_y = 6.0f;
                dispatch_character_wave_handle(6);
                charge_card_gauge(50);
            }
        } else {
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 2) {
                consume_spirit(200, 120);
                if (546 == 546)
                    position_x = static_cast<float>(position_x - facing * 320);
                position_y = static_cast<float>(position_y + 100.0);
                if (position_y > 350.0f)
                    position_y = 350.0f;
                velocity_x = 546 == 546 ? -5.0f : 5.0f;
                velocity_y = 15.0f;
                acceleration_y = 0.5f;
                dispatch_character_wave_handle(6);
                const float parameters[3] = {0.0f, 0.0f, 3.0f};
                spawn_owned_object_via_manager(821, position_x, static_cast<float>(position_y + 100.0),
                    static_cast<unsigned char>(facing), -1, reinterpret_cast<const unsigned *>(parameters), 3);
            }
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 3) {
                dispatch_character_wave_handle(14);
                charge_card_gauge(50);
                float parameters[3];
                for (int i = 0; i <= 5; ++i) {
                    if (skill_levels[6] >= 4 && i <= 4) {
                        parameters[0] = static_cast<float>(546 == 546 ? 35.5 - i * 9.0 : i * 9.0 + 34.5);
                        parameters[1] = 22.0f;
                        parameters[2] = 0.0f;
                        spawn_owned_object_via_manager(821,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                * static_cast<float>(facing * 50) + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                * 50.0 + position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    parameters[0] = static_cast<float>(546 == 546 ? 40.0 - i * 9.0 : i * 9.0 + 30.0);
                    parameters[1] = 25.0f;
                    parameters[2] = 0.0f;
                    spawn_owned_object_via_manager(821,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                            * static_cast<float>(facing * 50) + position_x),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                            * 50.0 + position_y + 100.0),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                parameters[0] = 0.0f;
                parameters[1] = 0.0f;
                parameters[2] = 4.0f;
                spawn_owned_object_via_manager(821, position_x, static_cast<float>(position_y + 100.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                attack_state.collision_result = 1;
            }
            if (sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 5) {
                if (546 == 546)
                    goto reimu_shot_action9_exit;
                set_action(9);
            }
        }
        return;
    }

// Shared550/551 body and direct560, ending before the high-table selector.
    reimu_shot_action9_exit:
    set_action(9);
    return;
    case 550: case 551:
        attack_state.skill_index = 10;
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 2)
            velocity_x = -2.0f;
        switch (sequence_index) {
        case 0:
            resolve_stage_surface_landing_transition();
            if (attack_state.collision_result == 3) {
                attack_state.collision_result = 0;
                next_sequence_block();
                dispatch_character_wave_handle(18);
                return;
            }
            break;
        case 1:
            if (frame_timer % 3 == 0) {
                if (frame_timer <= 9) {
                    float parameters[4];
                    parameters[1] = 0.0f;
                    parameters[2] = 4.0f;
                    parameters[3] = 0.0f;
                    for (float i = 0.0f; i < 8.0f; i += 1.0f) {
                        const unsigned int random = static_cast<unsigned int>(selector_random_roll(45));
                        parameters[0] = static_cast<float>(static_cast<double>(static_cast<float>(random)) + i * 45.0);
                        spawn_owned_object_via_manager(822,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(parameters[0])
                                * static_cast<float>(frame_timer * 20) * facing + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(parameters[0])
                                * static_cast<float>(frame_timer * 20) + position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 4);
                    }
                }
                if (frame_timer == 0) {
                    float parameters[4];
                    parameters[2] = 0.0f;
                    for (float sector = 0.0f; sector < 5.0f; sector += 1.0f) {
                        for (float layer = 0.0f; layer < 5.0f; layer += 1.0f) {
                            parameters[0] = static_cast<float>(sector * 72.0 - 90.0 + 162.0);
                            parameters[1] = static_cast<float>(layer * 18.0 + 8.0);
                            parameters[3] = static_cast<float>(layer + 30.0);
                            spawn_owned_object_via_manager(822,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(90.0 - sector * 72.0))
                                    * 250.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(90.0 - sector * 72.0))
                                    * 250.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 4);
                        }
                    }
                }
            }
            break;
        case 2: case 3:
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(10);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                color_alpha = 255;
                return;
            }
            if (color_alpha < 245)
                color_alpha = static_cast<unsigned char>(color_alpha + 10);
            else
                color_alpha = 255;
            break;
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            set_action(0);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 2) {
            velocity_x = -200.0f;
            position_y = static_cast<float>(position_y + 100.0);
            velocity_y = 2.0f;
            color_alpha = 0;
            acceleration_y = 0.5f;
        }
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 3) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        return;
        case 560:
        if (sequence_index == 0 || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 3;
        if (sequence_index == 1 || sequence_index == 2)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())
                && sequence_index < 3) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            select_sequence(3);
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (frame_timer == 0 && frame_index == 3 && sequence_index == 0) {
            const float parameters[3] = {0.0f, 12.0f, 0.0f};
            spawn_owned_object_via_manager(825, position_x, position_y,
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            dispatch_character_wave_handle(7);
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            velocity_x = 4.5f;
            velocity_y = 14.0f;
            acceleration_y = 0.75f;
        }
        return;

// First high-table families; continuation of the same action dispatcher.
        case 561:
        if (sequence_index == 0 || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 3;
        if (sequence_index == 1 || sequence_index == 2)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())
                && sequence_index < 3) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            select_sequence(3);
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (frame_timer == 0 && frame_index == 3 && sequence_index == 0) {
            const float parameters[3] = {0.0f, 12.0f, 0.0f};
            spawn_owned_object_via_manager(825, position_x, position_y,
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            dispatch_character_wave_handle(7);
        }
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 1) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            velocity_x = 4.5f;
            velocity_y = 22.5f;
            acceleration_y = 0.75f;
        }
        return;
        case 565: {
        if ((sequence_index == 0 && frame_index <= 1) || sequence_index == 1
                || sequence_index == 2 || sequence_index == 3 || sequence_index == 6 || sequence_index == 8)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 7;
        if ((565 == 565 ? input_b : input_c) == 0)
            work_flag_0 = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) && sequence_index < 1) {
            position_y = stage_surface_height_at_x(this);
            acceleration_y = 0.0f;
            velocity_y = 0.0f;
            select_sequence(1);
        }
        const double next_y = static_cast<double>(velocity_y) + position_y;
        if (stage_surface_height_at_x(this) >= next_y && velocity_y < 0.0f
                && (sequence_index == 4 || sequence_index == 5 || sequence_index == 7)) {
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            select_sequence(6);
        }
        if (sequence_index == 1) {
            if (sequence_time >= 10 && work_flag_0 != 0) {
                next_sequence_block();
                return;
            }
            if (sequence_time > 25) {
                select_sequence(8);
                return;
            }
        }
        if (sequence_index == 4 || sequence_index == 5) {
            velocity_x = static_cast<float>(velocity_x - 0.25);
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (sequence_index == 7) {
            velocity_x = static_cast<float>(velocity_x - static_cast<double>(0.1f));
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (sequence_index == 8) {
            velocity_x = static_cast<float>(velocity_x - static_cast<double>(0.4f));
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 8) {
            select_sequence(5);
            return;
        }
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 2) {
            velocity_x = 12.5f;
            velocity_y = 4.0f;
            acceleration_y = 0.9f;
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        if (sequence_index == 4 && frame_timer == 0 && frame_index == 4
                && work_flag_0 != 0 && skill_levels[7] >= 4) {
            select_sequence(7);
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            velocity_y = 10.0f;
            acceleration_y = 0.5f;
            return;
        }
        if (sequence_index == 7 && frame_timer == 0 && frame_index == 1) {
            const float parameters[3] = {-75.0f, 12.0f, 1.0f};
            spawn_owned_object_via_manager(825,
                static_cast<float>(static_cast<float>(facing * 85) + position_x),
                static_cast<float>(position_y + 117.0),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            dispatch_character_wave_handle(10);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4) {
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            velocity_y = 10.0f;
            acceleration_y = 0.5f;
            const float parameters[3] = {0.0f, 12.0f, 0.0f};
            spawn_owned_object_via_manager(825, position_x, position_y,
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            dispatch_character_wave_handle(7);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 7)
            set_action(0);
        return;
    }
        case 566: {
        if ((sequence_index == 0 && frame_index <= 1) || sequence_index == 1
                || sequence_index == 2 || sequence_index == 3 || sequence_index == 6 || sequence_index == 8)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 7;
        if ((566 == 565 ? input_b : input_c) == 0)
            work_flag_0 = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) && sequence_index < 1) {
            position_y = stage_surface_height_at_x(this);
            acceleration_y = 0.0f;
            velocity_y = 0.0f;
            select_sequence(1);
        }
        const double next_y = static_cast<double>(velocity_y) + position_y;
        if (stage_surface_height_at_x(this) >= next_y && velocity_y < 0.0f
                && (sequence_index == 4 || sequence_index == 5 || sequence_index == 7)) {
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            select_sequence(6);
        }
        if (sequence_index == 1) {
            if (sequence_time >= 10 && work_flag_0 != 0) {
                next_sequence_block();
                return;
            }
            if (sequence_time > 25) {
                select_sequence(8);
                return;
            }
        }
        if (sequence_index == 4 || sequence_index == 5) {
            velocity_x = static_cast<float>(velocity_x - 0.25);
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (sequence_index == 7) {
            velocity_x = static_cast<float>(velocity_x - static_cast<double>(0.1f));
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (sequence_index == 8) {
            velocity_x = static_cast<float>(velocity_x - static_cast<double>(0.4f));
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_time == 0 && frame_timer == 0
                && frame_index == 0 && sequence_index == 8) {
            select_sequence(5);
            return;
        }
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 2) {
            velocity_x = 12.5f;
            velocity_y = 4.0f;
            acceleration_y = 0.9f;
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        if (sequence_index == 4 && frame_timer == 0 && frame_index == 4
                && work_flag_0 != 0 && skill_levels[7] >= 4) {
            select_sequence(7);
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            velocity_y = 10.0f;
            acceleration_y = 0.5f;
            return;
        }
        if (sequence_index == 7 && frame_timer == 0 && frame_index == 1) {
            const float parameters[3] = {-75.0f, 12.0f, 1.0f};
            spawn_owned_object_via_manager(825,
                static_cast<float>(static_cast<float>(facing * 85) + position_x),
                static_cast<float>(position_y + 117.0),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            dispatch_character_wave_handle(10);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4) {
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            velocity_y = 10.0f;
            acceleration_y = 0.5f;
            const float parameters[3] = {0.0f, 12.0f, 0.0f};
            spawn_owned_object_via_manager(825, position_x, position_y,
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            dispatch_character_wave_handle(7);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 7)
            set_action(0);
        return;
    }
        case 600: {
        resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        const int limit = 600 == 600 ? 30 : 600 == 601 ? 60 : 45;
        if (sequence_index == 1 && sequence_time > limit) {
            next_sequence_block();
            return;
        }
        const int count_limit = 600 == 600 ? 5 : 600 == 601 ? 10 : 14;
        if (600 == 602
                ? sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 1 && work_short_0 < count_limit
                : sequence_index == 1 && work_short_0 < count_limit && sequence_time % 5 == 0) {
            dispatch_character_wave_handle(8);
            float angle;
            if (600 == 600)
                angle = static_cast<float>((work_short_0 - 2) * 45);
            else if (600 == 601)
                angle = static_cast<float>(work_short_0 * -36.0);
            else
                angle = static_cast<float>(static_cast<double>(static_cast<float>(mt19937_next_u32() % 70U)) - 35.0);
            float parameters[3] = {angle, 0.0f, static_cast<float>(work_short_0 % 3)};
            spawn_owned_object_via_manager(600 == 600 ? 850 : 600 == 601 ? 853 : 854,
                static_cast<float>(static_cast<float>(facing * 18) + position_x),
                static_cast<float>(position_y + 120.0),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            if (600 == 601) {
                parameters[0] = 0.0f;
                parameters[1] = 0.0f;
                spawn_owned_object_via_manager(860,
                    static_cast<float>(static_cast<float>(facing * 18) + position_x),
                    static_cast<float>(position_y + 120.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            }
            work_short_0 = static_cast<short>(work_short_0 + 1);
        }
        if (advance_frame_and_dispatch()) {
            set_action(0);
            if (600 != 602)
                publish_texture_state(6, static_cast<short>(600 == 600 ? 30 : 60));
        }
        if (sequence_index == 0 && frame_index == 2 && frame_timer == 0) {
            set_pending_gate_48a(40);
            dispatch_indexed_event_member(23);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(115,
                static_cast<float>(position_x - static_cast<signed char>(direction_bits) * 2),
                static_cast<float>(position_y + 120.0), direction_bits, 1);
            dispatch_indexed_sequence_window(0, 600 == 601 ? 5 : 2, 60);
            advance_secondary_event_effect_cycle();
        }
        return;
    }
        case 601: {
        resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        const int limit = 601 == 600 ? 30 : 601 == 601 ? 60 : 45;
        if (sequence_index == 1 && sequence_time > limit) {
            next_sequence_block();
            return;
        }
        const int count_limit = 601 == 600 ? 5 : 601 == 601 ? 10 : 14;
        if (601 == 602
                ? sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 1 && work_short_0 < count_limit
                : sequence_index == 1 && work_short_0 < count_limit && sequence_time % 5 == 0) {
            dispatch_character_wave_handle(8);
            float angle;
            if (601 == 600)
                angle = static_cast<float>((work_short_0 - 2) * 45);
            else if (601 == 601)
                angle = static_cast<float>(work_short_0 * -36.0);
            else
                angle = static_cast<float>(static_cast<double>(static_cast<float>(mt19937_next_u32() % 70U)) - 35.0);
            float parameters[3] = {angle, 0.0f, static_cast<float>(work_short_0 % 3)};
            spawn_owned_object_via_manager(601 == 600 ? 850 : 601 == 601 ? 853 : 854,
                static_cast<float>(static_cast<float>(facing * 18) + position_x),
                static_cast<float>(position_y + 120.0),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            if (601 == 601) {
                parameters[0] = 0.0f;
                parameters[1] = 0.0f;
                spawn_owned_object_via_manager(860,
                    static_cast<float>(static_cast<float>(facing * 18) + position_x),
                    static_cast<float>(position_y + 120.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            }
            work_short_0 = static_cast<short>(work_short_0 + 1);
        }
        if (advance_frame_and_dispatch()) {
            set_action(0);
            if (601 != 602)
                publish_texture_state(6, static_cast<short>(601 == 600 ? 30 : 60));
        }
        if (sequence_index == 0 && frame_index == 2 && frame_timer == 0) {
            set_pending_gate_48a(40);
            dispatch_indexed_event_member(23);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(115,
                static_cast<float>(position_x - static_cast<signed char>(direction_bits) * 2),
                static_cast<float>(position_y + 120.0), direction_bits, 1);
            dispatch_indexed_sequence_window(0, 601 == 601 ? 5 : 2, 60);
            advance_secondary_event_effect_cycle();
        }
        return;
    }
        case 602: {
        resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        const int limit = 602 == 600 ? 30 : 602 == 601 ? 60 : 45;
        if (sequence_index == 1 && sequence_time > limit) {
            next_sequence_block();
            return;
        }
        const int count_limit = 602 == 600 ? 5 : 602 == 601 ? 10 : 14;
        if (602 == 602
                ? sequence_time == 0 && frame_timer == 0
                    && frame_index == 0 && sequence_index == 1 && work_short_0 < count_limit
                : sequence_index == 1 && work_short_0 < count_limit && sequence_time % 5 == 0) {
            dispatch_character_wave_handle(8);
            float angle;
            if (602 == 600)
                angle = static_cast<float>((work_short_0 - 2) * 45);
            else if (602 == 601)
                angle = static_cast<float>(work_short_0 * -36.0);
            else
                angle = static_cast<float>(static_cast<double>(static_cast<float>(mt19937_next_u32() % 70U)) - 35.0);
            float parameters[3] = {angle, 0.0f, static_cast<float>(work_short_0 % 3)};
            spawn_owned_object_via_manager(602 == 600 ? 850 : 602 == 601 ? 853 : 854,
                static_cast<float>(static_cast<float>(facing * 18) + position_x),
                static_cast<float>(position_y + 120.0),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            if (602 == 601) {
                parameters[0] = 0.0f;
                parameters[1] = 0.0f;
                spawn_owned_object_via_manager(860,
                    static_cast<float>(static_cast<float>(facing * 18) + position_x),
                    static_cast<float>(position_y + 120.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            }
            work_short_0 = static_cast<short>(work_short_0 + 1);
        }
        if (advance_frame_and_dispatch()) {
            set_action(0);
            if (602 != 602)
                publish_texture_state(6, static_cast<short>(602 == 600 ? 30 : 60));
        }
        if (sequence_index == 0 && frame_index == 2 && frame_timer == 0) {
            set_pending_gate_48a(40);
            dispatch_indexed_event_member(23);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(115,
                static_cast<float>(position_x - static_cast<signed char>(direction_bits) * 2),
                static_cast<float>(position_y + 120.0), direction_bits, 1);
            dispatch_indexed_sequence_window(0, 602 == 601 ? 5 : 2, 60);
            advance_secondary_event_effect_cycle();
        }
        return;
    }
        case 604:
        resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        if ((sequence_index == 1 && sequence_time > (604 == 606 ? 90 : 30))
                || (sequence_index == 2 && 604 != 605
                    && sequence_time > (604 == 606 ? 70 : 30))) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 0 && frame_index == 6 && frame_timer == 0) {
            set_pending_gate_48a(40);
            dispatch_indexed_event_member(23);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(115, static_cast<float>(static_cast<float>(static_cast<signed char>(direction_bits) * 7) + position_x),
                static_cast<float>(position_y + 226.0), direction_bits, 1);
            dispatch_indexed_sequence_window(0, 604 == 604 ? 2 : 604 == 605 ? 3 : 4, 60);
            advance_secondary_event_effect_cycle();
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 8) {
            const float parameters[1] = {0.0f};
            if (604 == 605) {
                spawn_owned_object_via_manager(855,
                    static_cast<float>(static_cast<float>(facing * 75) + position_x), position_y,
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 1);
                spawn_owned_object_via_manager(855,
                    static_cast<float>(position_x - static_cast<float>(facing * 75)), position_y,
                    static_cast<unsigned char>(-facing), 1, reinterpret_cast<const unsigned *>(parameters), 1);
            } else {
                spawn_owned_object_via_manager(604 == 604 ? 851 : 856, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 1);
            }
            dispatch_character_wave_handle(9);
        }
        return;

// Middle high-table families; no separate callable boundary.
        case 605:
        resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        if ((sequence_index == 1 && sequence_time > (605 == 606 ? 90 : 30))
                || (sequence_index == 2 && 605 != 605
                    && sequence_time > (605 == 606 ? 70 : 30))) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 0 && frame_index == 6 && frame_timer == 0) {
            set_pending_gate_48a(40);
            dispatch_indexed_event_member(23);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(115, static_cast<float>(static_cast<float>(static_cast<signed char>(direction_bits) * 7) + position_x),
                static_cast<float>(position_y + 226.0), direction_bits, 1);
            dispatch_indexed_sequence_window(0, 605 == 604 ? 2 : 605 == 605 ? 3 : 4, 60);
            advance_secondary_event_effect_cycle();
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 8) {
            const float parameters[1] = {0.0f};
            if (605 == 605) {
                spawn_owned_object_via_manager(855,
                    static_cast<float>(static_cast<float>(facing * 75) + position_x), position_y,
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 1);
                spawn_owned_object_via_manager(855,
                    static_cast<float>(position_x - static_cast<float>(facing * 75)), position_y,
                    static_cast<unsigned char>(-facing), 1, reinterpret_cast<const unsigned *>(parameters), 1);
            } else {
                spawn_owned_object_via_manager(605 == 604 ? 851 : 856, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 1);
            }
            dispatch_character_wave_handle(9);
        }
        return;

// Middle high-table families; no separate callable boundary.
        case 606:
        resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        if ((sequence_index == 1 && sequence_time > (606 == 606 ? 90 : 30))
                || (sequence_index == 2 && 606 != 605
                    && sequence_time > (606 == 606 ? 70 : 30))) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 0 && frame_index == 6 && frame_timer == 0) {
            set_pending_gate_48a(40);
            dispatch_indexed_event_member(23);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(115, static_cast<float>(static_cast<float>(static_cast<signed char>(direction_bits) * 7) + position_x),
                static_cast<float>(position_y + 226.0), direction_bits, 1);
            dispatch_indexed_sequence_window(0, 606 == 604 ? 2 : 606 == 605 ? 3 : 4, 60);
            advance_secondary_event_effect_cycle();
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 8) {
            const float parameters[1] = {0.0f};
            if (606 == 605) {
                spawn_owned_object_via_manager(855,
                    static_cast<float>(static_cast<float>(facing * 75) + position_x), position_y,
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 1);
                spawn_owned_object_via_manager(855,
                    static_cast<float>(position_x - static_cast<float>(facing * 75)), position_y,
                    static_cast<unsigned char>(-facing), 1, reinterpret_cast<const unsigned *>(parameters), 1);
            } else {
                spawn_owned_object_via_manager(606 == 604 ? 851 : 856, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 1);
            }
            dispatch_character_wave_handle(9);
        }
        return;

// Middle high-table families; no separate callable boundary.
        case 608:
        landing_sequence = 3;
        if ((sequence_index == 0 && frame_index <= 3) || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        if (sequence_index == 1 && sequence_time > 20) {
            next_sequence_block();
            return;
        }
        if (sequence_index < 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(landing_sequence);
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(0);
            publish_texture_state(6, 60);
        }
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 4) {
                dispatch_indexed_sequence_window(0, 1, 60);
                advance_secondary_event_effect_cycle();
                set_pending_gate_48a(40);
                dispatch_indexed_event_member(23);
                const int direction_bits = static_cast<unsigned char>(facing);
                emit_effect(115, static_cast<float>(static_cast<float>(static_cast<signed char>(direction_bits) * 24) + position_x),
                    static_cast<float>(position_y + 144.0), direction_bits, 1);
            }
            if (frame_timer == 0 && frame_index == 5) {
                velocity_x = -2.0f;
                velocity_y = 7.5f;
                acceleration_y = 0.3f;
            }
            if (frame_timer == 0 && frame_index == 10)
                work_short_0 = 1;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3)
            set_action(9);
        if (work_short_0 > 0) {
            work_short_1 = static_cast<short>(work_short_1 - 1);
            if (work_short_1 <= 0 && work_short_2 < 3) {
                float parameters[3] = {static_cast<float>(work_short_2 * 10.0 - 80.0), 0.0f, 0.0f};
                spawn_owned_object_via_manager(858,
                    static_cast<float>(static_cast<float>(facing * 78) + position_x),
                    static_cast<float>(position_y + 120.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                parameters[0] = 0.0f;
                parameters[1] = 0.0f;
                parameters[2] = 2.0f;
                spawn_owned_object_via_manager(858,
                    static_cast<float>(static_cast<float>(facing * 78) + position_x),
                    static_cast<float>(position_y + 120.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                dispatch_character_wave_handle(11);
                work_short_1 = 6;
                work_short_2 = static_cast<short>(work_short_2 + 1);
            }
        }
        return;
        case 609:
        resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        if ((sequence_index == 1 && (sequence_time > 40 || work_short_4 == 1))
                || (sequence_index == 2 && sequence_time > 24)) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 5) {
            const float parameters[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(852,
                static_cast<float>(static_cast<float>(facing * 228) + position_x),
                static_cast<float>(position_y + 93.0),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            dispatch_character_wave_handle(12);
        }
        return;
        case 610:
        resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        if (sequence_index == 1 && sequence_time > 60) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch()) {
            set_action(0);
            publish_texture_state(6, 120);
        }
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 7) {
            spawn_owned_object_via_manager(859,
                static_cast<float>(static_cast<float>(facing * 280) + position_x),
                static_cast<float>(position_y + 93.0),
                static_cast<unsigned char>(facing), 1, 0, 0);
            dispatch_character_wave_handle(13);
        }
        return;
        case 612: {
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 1) {
                center_x = 0.0f;
                center_y = 50.0f;
                scale_x = 1.0f;
                scale_y = 1.0f;
                color_alpha = 255;
                color_red = 255;
                color_green = 255;
                color_blue = 255;
                dispatch_character_wave_handle(2);
            }
            if (frame_index > 0) {
                if (scale_x > 0.0f) {
                    scale_x = static_cast<float>(scale_x - static_cast<double>(0.1f));
                    scale_y = static_cast<float>(scale_y + static_cast<double>(0.2f));
                }
                if (color_alpha > 25)
                    color_alpha = static_cast<unsigned char>(color_alpha - 25);
                else
                    color_alpha = 0;
            }
        }
        if (sequence_index == 2) {
            if (frame_index == 0) {
                if (scale_x < 1.0f) {
                    scale_x = static_cast<float>(scale_x + static_cast<double>(0.1f));
                    scale_y = static_cast<float>(scale_y - static_cast<double>(0.2f));
                    color_alpha = static_cast<unsigned char>(color_alpha + 25);
                } else {
                    scale_x = 1.0f;
                    scale_y = 1.0f;
                    color_alpha = 255;
                }
            }
            if (frame_index < 3)
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.7f));
        }
        if (sequence_index == 3) {
            if (attack_state.collision_result != 0 && static_cast<signed char>(attack_state.remaining_hits) > 0)
                attack_state.collision_result = 0;
            const double next_y = static_cast<double>(velocity_y) + position_y;
            if (stage_surface_height_at_x(this) >= next_y && velocity_y < 0.0f) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                next_sequence_block();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 3) {
            dispatch_indexed_sequence_window(0, 2, 60);
            advance_secondary_event_effect_cycle();
            set_pending_gate_48a(40);
            dispatch_indexed_event_member(23);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) {
            position_x = static_cast<float>(attack_state.opponent->position_x - facing * 180);
            position_y = 150.0f;
            velocity_x = 6.0f;
            velocity_y = 8.0f;
            dispatch_character_wave_handle(6);
        }
        if (sequence_index == 2 && frame_index == 3 && frame_timer == 0) {
            velocity_x = 7.5f;
            velocity_y = -24.0f;
        }
        return;
    }
        case 614:
        if (sequence_index == 0 || sequence_index == 3 || sequence_index == 4 || sequence_index == 7)
            resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            if (sequence_index < 3) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(3);
                return;
            }
            if (sequence_index > 3 && sequence_index < 7) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(7);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 1) {
                dispatch_indexed_sequence_window(0, 3, 60);
                advance_secondary_event_effect_cycle();
                set_pending_gate_48a(40);
                dispatch_indexed_event_member(23);
                emit_effect(115, static_cast<float>(static_cast<float>(facing * 24) + position_x),
                    static_cast<float>(position_y + 144.0), static_cast<unsigned char>(facing), 1);
            }
            if (frame_timer == 0 && frame_index == 3) {
                const float parameters[3] = {0.0f, 12.0f, 0.0f};
                spawn_owned_object_via_manager(825, position_x, position_y,
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                dispatch_character_wave_handle(7);
            }
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            velocity_x = 6.0f;
            velocity_y = 10.0f;
            acceleration_y = 1.25f;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0
                && sequence_index == 4 && work_short_0 < 2) {
            work_short_0 = static_cast<short>(work_short_0 + 1);
            select_sequence(0);
            frame_timer = 0;
            frame_index = 3;
            const float parameters[3] = {0.0f, 12.0f, 0.0f};
            spawn_owned_object_via_manager(825, position_x, position_y,
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            dispatch_character_wave_handle(7);
        }
        if (sequence_index == 4 && frame_timer == 0 && frame_index == 2) {
            const float parameters[3] = {0.0f, 12.0f, 0.0f};
            spawn_owned_object_via_manager(825, position_x, position_y,
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            dispatch_character_wave_handle(7);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            velocity_x = 6.0f;
            velocity_y = 16.0f;
            acceleration_y = 0.5f;
        }
        if (sequence_index == 5 && frame_timer == 0) {
            if (frame_index == 5) {
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                const float parameters[3] = {-75.0f, 12.0f, 1.0f};
                spawn_owned_object_via_manager(825,
                    static_cast<float>(static_cast<float>(facing * 85) + position_x),
                    static_cast<float>(position_y + 117.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                dispatch_character_wave_handle(10);
            }
            if (frame_timer == 0 && frame_index == 6) {
                acceleration_y = 0.1f;
                velocity_x = static_cast<float>(velocity_x * 0.5);
                velocity_y = static_cast<float>(velocity_y * 0.5);
            }
            if (frame_timer == 0 && frame_index == 8)
                acceleration_y = 0.5f;
        }
        return;
        case 616: {
        if (sequence_index == 8)
            resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        const int sequence_five_frame = 5;
        const int sequence_five_limit = sequence_five_frame + 115;
        // The target indexes this seven-entry table with sequence - 1 and
        // uses an unsigned upper-bound guard; retain that signed-load/unsigned
        // range behavior for zero and negative sequence values.
        switch (static_cast<unsigned int>(static_cast<int>(sequence_index) - 1)) {
        case 0: case 1: {
            velocity_y -= acceleration_y;
            const double next_y = static_cast<double>(velocity_y) + position_y;
            if (stage_surface_height_at_x(this) + 300.0 >= next_y && velocity_y < 0.0f) {
                zero_velocity_acceleration();
                select_sequence(3);
                position_y = static_cast<float>(stage_surface_height_at_x(this) + 280.0);
                float parameters[3];
                parameters[2] = 2.0f;
                for (float i = 0.0f; i < 8.0f; i += 1.0f) {
                    parameters[0] = static_cast<float>(i * 45.0);
                    parameters[1] = 30.0f;
                    spawn_owned_object_via_manager(866, position_x, stage_surface_height_at_x(this),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                return;
            }
            break;
        }
        case 2:
            position_y = static_cast<float>(stage_surface_height_at_x(this) + 280.0 + work_float_0);
            work_float_0 = static_cast<float>(work_float_0 + 2.0);
            if (work_float_0 > 20.0f)
                work_float_0 = 20.0f;
            break;
        case 3: case 4: {
            velocity_x = static_cast<float>(velocity_x + static_cast<double>(0.2f));
            if (velocity_x > 8.0f)
                velocity_x = 8.0f;
            const double current_y = position_y;
            if (stage_surface_height_at_x(this) + 300.0 < current_y) {
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.2f));
                const double next_y = static_cast<double>(velocity_y) + position_y;
                if (stage_surface_height_at_x(this) + 300.0 >= next_y) {
                    position_y = static_cast<float>(stage_surface_height_at_x(this) + 300.0);
                    velocity_y = 0.0f;
                }
            }
            if (sequence_index == 5 && sequence_time >= sequence_five_limit) {
                next_sequence_block();
                velocity_y = 4.5f;
                velocity_x = -4.0f;
                acceleration_y = 0.5f;
            }
            break;
        }
        case 5: case 6:
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(8);
            }
            break;
        default:
            // The target's unsigned range branch falls through to this shared post-switch continuation.
            break;
        }
        if (advance_frame_and_dispatch()) {
            goto reimu_complete_action0_619;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = 0.0f;
            velocity_y = 25.0f;
            acceleration_y = 0.7f;
            const float parameters[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(866, position_x,
                static_cast<float>(stage_surface_height_at_x(this) + 150.0),
                static_cast<unsigned char>(facing), -1, reinterpret_cast<const unsigned *>(parameters), 3);
            dispatch_indexed_sequence_window(0, 3, 60);
            advance_secondary_event_effect_cycle();
            set_pending_gate_48a(120);
            dispatch_indexed_event_member(23);
            const unsigned int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(115,
                static_cast<float>(static_cast<float>(static_cast<signed char>(direction_bits) * 24) + position_x),
                static_cast<float>(position_y + 144.0), direction_bits, 1);
        }
        if (sequence_index == 3 && frame_timer == 0 && frame_index == sequence_five_frame)
            set_pending_gate_48a(1);
        return;
        }

        case BEGIN_SEVEN_ORB_SPELL:
        resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        if (sequence_index == 1 && sequence_time >= 20) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch()) {
reimu_complete_action0_619:
            set_action(0);
            return;
        }
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 3) {
                dispatch_indexed_sequence_window(0, 5, 60);
                advance_secondary_event_effect_cycle();
                set_pending_gate_48a(40);
                dispatch_indexed_event_member(23);
                emit_effect(115, position_x, static_cast<float>(position_y + 120.0),
                    static_cast<unsigned char>(facing), 1);
            }
            if (frame_timer == 0 && frame_index == 5) {
                dispatch_character_wave_handle(22);
                for (float i = 0.0f; i < 7.0f; i += 1.0f) {
                    const float parameters[4] = {
                        static_cast<float>(static_cast<double>(51.4f) * i), 0.0f, 0.0f, i};
                    if (lookup_orientation_sine_quantized_abs(parameters[0]) > 0.0f) {
                        spawn_owned_object_via_manager(SEVEN_ORB_OBJECT, position_x,
                            static_cast<float>(stage_surface_height_at_x(this) + 150.0),
                            static_cast<unsigned char>(facing), -1, reinterpret_cast<const unsigned *>(parameters), 4);
                    } else {
                        spawn_owned_object_via_manager(SEVEN_ORB_OBJECT, position_x,
                            static_cast<float>(stage_surface_height_at_x(this) + 150.0),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 4);
                    }
                }
                orb_charge_ticks = 900;
                orb_charges = 0;
                orb_charge_locked = 0;
            }
        }
        return;

// Late high-table actions; continuation of the same dispatcher.
        case 650: {
        if (sequence_index == 4)
            resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        if (sequence_index == 1 && sequence_time > (650 == 650 ? 30 : 60)) {
            next_sequence_block();
            return;
        }
        if (650 == 650 && sequence_index > 1 && sequence_index < 4) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(4);
                return;
            }
        }
        if (sequence_index == 1 && work_short_0 < (650 == 650 ? 5 : 10)
                && sequence_time % 5 == 0) {
            dispatch_character_wave_handle(8);
            float parameters[3] = {
                650 == 650 ? static_cast<float>((work_short_0 - 2) * 30)
                    : static_cast<float>(work_short_0 * -45.0),
                0.0f, static_cast<float>(work_short_0 % 3)};
            spawn_owned_object_via_manager(650 == 650 ? 850 : 853,
                static_cast<float>(static_cast<float>(facing * 18) + position_x),
                static_cast<float>(position_y + 120.0),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            if (650 == 651) {
                parameters[0] = 0.0f;
                parameters[1] = 0.0f;
                spawn_owned_object_via_manager(860,
                    static_cast<float>(static_cast<float>(facing * 18) + position_x),
                    static_cast<float>(position_y + 120.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            }
            work_short_0 = static_cast<short>(work_short_0 + 1);
        }
        if (650 == 651 && sequence_index > 1 && sequence_index < 4) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(4);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_index == 0 && frame_index == 2 && frame_timer == 0) {
            set_pending_gate_48a(40);
            dispatch_indexed_event_member(23);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(115, static_cast<float>(position_x - static_cast<signed char>(direction_bits) * 2),
                static_cast<float>(position_y + 120.0), direction_bits, 1);
            dispatch_indexed_sequence_window(0, 650 == 650 ? 2 : 5, 60);
            advance_secondary_event_effect_cycle();
        }
        return;
    }
        case 651: {
        if (sequence_index == 4)
            resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        if (sequence_index == 1 && sequence_time > (651 == 650 ? 30 : 60)) {
            next_sequence_block();
            return;
        }
        if (651 == 650 && sequence_index > 1 && sequence_index < 4) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(4);
                return;
            }
        }
        if (sequence_index == 1 && work_short_0 < (651 == 650 ? 5 : 10)
                && sequence_time % 5 == 0) {
            dispatch_character_wave_handle(8);
            float parameters[3] = {
                651 == 650 ? static_cast<float>((work_short_0 - 2) * 30)
                    : static_cast<float>(work_short_0 * -45.0),
                0.0f, static_cast<float>(work_short_0 % 3)};
            spawn_owned_object_via_manager(651 == 650 ? 850 : 853,
                static_cast<float>(static_cast<float>(facing * 18) + position_x),
                static_cast<float>(position_y + 120.0),
                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            if (651 == 651) {
                parameters[0] = 0.0f;
                parameters[1] = 0.0f;
                spawn_owned_object_via_manager(860,
                    static_cast<float>(static_cast<float>(facing * 18) + position_x),
                    static_cast<float>(position_y + 120.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
            }
            work_short_0 = static_cast<short>(work_short_0 + 1);
        }
        if (651 == 651 && sequence_index > 1 && sequence_index < 4) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(4);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_index == 0 && frame_index == 2 && frame_timer == 0) {
            set_pending_gate_48a(40);
            dispatch_indexed_event_member(23);
            const int direction_bits = static_cast<unsigned char>(facing);
            emit_effect(115, static_cast<float>(position_x - static_cast<signed char>(direction_bits) * 2),
                static_cast<float>(position_y + 120.0), direction_bits, 1);
            dispatch_indexed_sequence_window(0, 651 == 650 ? 2 : 5, 60);
            advance_secondary_event_effect_cycle();
        }
        return;
    }
        case 658:
        landing_sequence = 3;
        if (sequence_index == 3)
            resolve_stage_surface_landing_transition();
        publish_texture_state(6, 2);
        if (sequence_index == 1 && sequence_time > 20) {
            next_sequence_block();
            return;
        }
        velocity_y -= acceleration_y;
        if (sequence_index < 3) {
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(landing_sequence);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 4) {
                dispatch_indexed_sequence_window(0, 1, 60);
                advance_secondary_event_effect_cycle();
                set_pending_gate_48a(40);
                dispatch_indexed_event_member(23);
                const int direction_bits = static_cast<unsigned char>(facing);
                emit_effect(115, static_cast<float>(static_cast<float>(static_cast<signed char>(direction_bits) * 24) + position_x),
                    static_cast<float>(position_y + 144.0), direction_bits, 1);
            }
            if (frame_timer == 0 && frame_index == 5) {
                velocity_x = -2.0f;
                velocity_y = 7.5f;
                acceleration_y = 0.3f;
            }
            if (frame_timer == 0 && frame_index == 10)
                work_short_0 = 1;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3)
            set_action(9);
        if (work_short_0 > 0) {
            work_short_1 = static_cast<short>(work_short_1 - 1);
            if (work_short_1 <= 0 && work_short_2 < 3) {
                float parameters[3] = {static_cast<float>(work_short_2 * 10.0 - 80.0), 0.0f, 0.0f};
                spawn_owned_object_via_manager(858,
                    static_cast<float>(static_cast<float>(facing * 78) + position_x),
                    static_cast<float>(position_y + 120.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                parameters[0] = 0.0f;
                parameters[1] = 0.0f;
                parameters[2] = 2.0f;
                spawn_owned_object_via_manager(858,
                    static_cast<float>(static_cast<float>(facing * 78) + position_x),
                    static_cast<float>(position_y + 120.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                dispatch_character_wave_handle(11);
                work_short_1 = 6;
                work_short_2 = static_cast<short>(work_short_2 + 1);
            }
        }
        return;
        case RELEASE_SEVEN_ORB_SPELL:
        publish_texture_state(6, 2);
        if (sequence_index == 1) {
            if (sequence_time >= 240) {
                next_sequence_block();
                acceleration_y = 0.2f;
                return;
            }
            if (sequence_time <= 180) {
                if (sequence_time % 2 == 0) {
                    float parameters[3];
                    for (float i = 0.0f; i < 3.0f; i += 1.0f) {
                        parameters[0] = static_cast<float>(i * 120.0 + work_float_0);
                        parameters[1] = 30.0f;
                        parameters[2] = 3.0f;
                        spawn_owned_object_via_manager(SEVEN_ORB_OBJECT,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                * 80.0 * facing + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                * 80.0 + (static_cast<double>(position_y) + 100.0)),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    for (float i = 0.0f; i < 4.0f; i += 1.0f) {
                        parameters[0] = static_cast<float>(i * 90.0 - work_float_0);
                        parameters[1] = 30.0f;
                        parameters[2] = 3.0f;
                        spawn_owned_object_via_manager(SEVEN_ORB_OBJECT,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                * 80.0 * facing + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                * 80.0 + (static_cast<double>(position_y) + 100.0)),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    work_float_0 = static_cast<float>(work_float_0 + 4.0);
                }
                if (sequence_time % 8 == 0) {
                    const float parameters[3] = {0.0f, 0.0f, 4.0f};
                    spawn_owned_object_via_manager(SEVEN_ORB_OBJECT, position_x, static_cast<float>(position_y + 100.0),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
                if (sequence_time % 10 == 0) {
                    const float parameters[3] = {
                        static_cast<float>(static_cast<unsigned int>(selector_random_roll(360))), 0.0f, 5.0f};
                    spawn_owned_object_via_manager(SEVEN_ORB_OBJECT, position_x, static_cast<float>(position_y + 100.0),
                        static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            }
        }
        if (sequence_index == 2 || sequence_index == 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(4);
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(0);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            dispatch_character_wave_handle(24);
            publish_battle_layout_scalar(8.0f);
        }
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 2) {
            advance_secondary_event_effect_cycle();
            set_pending_gate_48a(40);
            dispatch_indexed_event_member(23);
            emit_effect(115, position_x, static_cast<float>(position_y + 120.0),
                static_cast<unsigned char>(facing), 1);
            orb_charge_ticks = 0;
            orb_charges = 0;
            orb_charge_locked = 0;
        }
        return;
        case FIGHTER_USE_SPIRITUAL_STRIKE_CARD:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 6) {
            dispatch_indexed_event_member(55);
            emit_effect(140, position_x, static_cast<float>(position_y + 100.0),
                static_cast<unsigned char>(facing), 1);
            emit_effect(140, position_x, static_cast<float>(position_y + 100.0),
                static_cast<unsigned char>(facing), 1);
            emit_effect(140, position_x, static_cast<float>(position_y + 100.0),
                static_cast<unsigned char>(facing), 1);
            emit_effect(141, position_x, static_cast<float>(position_y + 100.0),
                static_cast<unsigned char>(facing), -1);
            emit_effect(142, position_x, position_y, static_cast<unsigned char>(facing), -1);
        }
        return;
        case FIGHTER_USE_GUARD_REVERSAL_CARD:
        resolve_stage_surface_landing_transition();
        if (velocity_x > 0.0f)
            velocity_x = static_cast<float>(velocity_x - 1.5);
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (advance_frame_and_dispatch())
            set_action(0);
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 3)
                velocity_x = 20.0f;
            if (frame_timer == 0 && frame_index == 4)
                dispatch_indexed_event_member(28);
        }
        return;
        case 710:
        if (sequence_index == 6)
            resolve_stage_surface_landing_transition();
        if (sequence_index >= 1 && sequence_index <= 5) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(6);
                dispatch_indexed_event_member(30);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(700);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = policy_x;
            velocity_y = policy_y;
            acceleration_y = policy_scale;
        }
        if (sequence_index == 3 && sequence_time >= 20) {
            next_sequence_block();
            velocity_x = static_cast<float>(velocity_x * 0.25);
            velocity_y = static_cast<float>(velocity_y * 0.25);
            acceleration_y = 710 == 710 ? 0.1f : 0.0f;
            return;
        }
        if (sequence_index == 4 && frame_timer == 0) {
            if (frame_index == 1) {
                dispatch_character_wave_handle(4);
                const unsigned int mode = static_cast<unsigned int>(g_battle_difficulty);
                float parameters[3];
                if (710 == 710) {
                    switch (mode) {
                    case 3:
                        for (float i = 0.0f; i < 8.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 45.0 + (-static_cast<double>(atan2_degrees(
                                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y),
                                    static_cast<float>((static_cast<double>(attack_state.opponent->position_x) - position_x) * facing)))));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(900,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                        }
                        break;
                    case 2:
                        for (float i = 0.0f; i < 6.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 60.0 + (-static_cast<double>(atan2_degrees(
                                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y),
                                    static_cast<float>((static_cast<double>(attack_state.opponent->position_x) - position_x) * facing)))));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(900,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                        }
                        break;
                    case 1:
                        for (float i = 0.0f; i < 4.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 90.0 + (-static_cast<double>(atan2_degrees(
                                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y),
                                    static_cast<float>((static_cast<double>(attack_state.opponent->position_x) - position_x) * facing)))));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(900,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                        }
                        break;
                    case 0:
                        for (float i = 0.0f; i < 3.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 120.0 + (-static_cast<double>(atan2_degrees(
                                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y),
                                    static_cast<float>((static_cast<double>(attack_state.opponent->position_x) - position_x) * facing)))));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(900,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                        }
                        break;
                    default:
                        break;
                    }
                } else {
                    switch (mode) {
                    case 3:
                        for (float i = 0.0f; i < 6.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 36.0 + (-static_cast<double>(atan2_degrees(
                                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y),
                                    static_cast<float>((static_cast<double>(attack_state.opponent->position_x) - position_x) * facing))) - 90.0));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(900,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                        }
                        break;
                    case 2:
                        for (float i = 0.0f; i < 5.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 45.0 + (-static_cast<double>(atan2_degrees(
                                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y),
                                    static_cast<float>((static_cast<double>(attack_state.opponent->position_x) - position_x) * facing))) - 90.0));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(900,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                        }
                        break;
                    case 1:
                        for (float i = 0.0f; i < 4.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 60.0 + (-static_cast<double>(atan2_degrees(
                                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y),
                                    static_cast<float>((static_cast<double>(attack_state.opponent->position_x) - position_x) * facing))) - 90.0));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(900,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                        }
                        break;
                    case 0:
                        for (float i = 0.0f; i < 3.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 60.0 + (-static_cast<double>(atan2_degrees(
                                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y),
                                    static_cast<float>((static_cast<double>(attack_state.opponent->position_x) - position_x) * facing))) - 60.0));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(900,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                        }
                        break;
                    default:
                        break;
                    }
                }
            }
            if (frame_timer == 0 && frame_index == 3)
                acceleration_y = 0.1f;
        }
        return;

// Final high-table families; continuation of the same staged dispatcher.
        case 711:
        if (sequence_index == 6)
            resolve_stage_surface_landing_transition();
        if (sequence_index >= 1 && sequence_index <= 5) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(6);
                dispatch_indexed_event_member(30);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(700);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = policy_x;
            velocity_y = policy_y;
            acceleration_y = policy_scale;
        }
        if (sequence_index == 3 && sequence_time >= 20) {
            next_sequence_block();
            velocity_x = static_cast<float>(velocity_x * 0.25);
            velocity_y = static_cast<float>(velocity_y * 0.25);
            acceleration_y = 711 == 710 ? 0.1f : 0.0f;
            return;
        }
        if (sequence_index == 4 && frame_timer == 0) {
            if (frame_index == 1) {
                dispatch_character_wave_handle(4);
                const unsigned int mode = static_cast<unsigned int>(g_battle_difficulty);
                float parameters[3];
                if (711 == 710) {
                    switch (mode) {
                    case 3:
                        for (float i = 0.0f; i < 8.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 45.0 + (-static_cast<double>(atan2_degrees(
                                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y),
                                    static_cast<float>((static_cast<double>(attack_state.opponent->position_x) - position_x) * facing)))));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(900,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                        }
                        break;
                    case 2:
                        for (float i = 0.0f; i < 6.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 60.0 + (-static_cast<double>(atan2_degrees(
                                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y),
                                    static_cast<float>((static_cast<double>(attack_state.opponent->position_x) - position_x) * facing)))));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(900,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                        }
                        break;
                    case 1:
                        for (float i = 0.0f; i < 4.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 90.0 + (-static_cast<double>(atan2_degrees(
                                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y),
                                    static_cast<float>((static_cast<double>(attack_state.opponent->position_x) - position_x) * facing)))));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(900,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                        }
                        break;
                    case 0:
                        for (float i = 0.0f; i < 3.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 120.0 + (-static_cast<double>(atan2_degrees(
                                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y),
                                    static_cast<float>((static_cast<double>(attack_state.opponent->position_x) - position_x) * facing)))));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(900,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                        }
                        break;
                    default:
                        break;
                    }
                } else {
                    switch (mode) {
                    case 3:
                        for (float i = 0.0f; i < 6.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 36.0 + (-static_cast<double>(atan2_degrees(
                                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y),
                                    static_cast<float>((static_cast<double>(attack_state.opponent->position_x) - position_x) * facing))) - 90.0));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(900,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                        }
                        break;
                    case 2:
                        for (float i = 0.0f; i < 5.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 45.0 + (-static_cast<double>(atan2_degrees(
                                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y),
                                    static_cast<float>((static_cast<double>(attack_state.opponent->position_x) - position_x) * facing))) - 90.0));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(900,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                        }
                        break;
                    case 1:
                        for (float i = 0.0f; i < 4.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 60.0 + (-static_cast<double>(atan2_degrees(
                                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y),
                                    static_cast<float>((static_cast<double>(attack_state.opponent->position_x) - position_x) * facing))) - 90.0));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(900,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                        }
                        break;
                    case 0:
                        for (float i = 0.0f; i < 3.0f; i += 1.0f) {
                            parameters[0] = static_cast<float>(
                                i * 60.0 + (-static_cast<double>(atan2_degrees(
                                    static_cast<float>(static_cast<double>(attack_state.opponent->position_y) - position_y),
                                    static_cast<float>((static_cast<double>(attack_state.opponent->position_x) - position_x) * facing))) - 60.0));
                            parameters[1] = 4.0f;
                            parameters[2] = 0.0f;
                            spawn_owned_object_via_manager(900,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                    * 100.0 * facing + position_x),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                    * 100.0 + position_y + 100.0),
                                static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                        }
                        break;
                    default:
                        break;
                    }
                }
            }
            if (frame_timer == 0 && frame_index == 3)
                acceleration_y = 0.1f;
        }
        return;

// Final high-table families; continuation of the same staged dispatcher.
        case 720:
        if ((sequence_index == 0 && frame_index <= 3) || sequence_index == 6)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 0 && frame_index > 3) {
            if (scale_x > 0.0f) {
                scale_x = static_cast<float>(scale_x - static_cast<double>(0.1f));
                scale_y = static_cast<float>(scale_y + static_cast<double>(0.2f));
            }
            if (color_alpha > 25)
                color_alpha = static_cast<unsigned char>(color_alpha - 25);
        }
        if (sequence_index == 1) {
            scale_x = 1.0f;
            scale_y = 1.0f;
            color_alpha = 0;
        }
        if (sequence_index == 2) {
            if (color_alpha <= 235)
                color_alpha = static_cast<unsigned char>(color_alpha + 20);
            else
                color_alpha = 255;
        }
        if (sequence_index == 3) {
            if (sequence_time == 90) {
                work_short_0 = 1;
                dispatch_character_wave_handle(8);
            }
            if (sequence_time == 120) {
                next_sequence_block();
                acceleration_y = 0.25f;
                return;
            }
        }
        if (sequence_index == 4 || sequence_index == 5) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(6);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(700);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2) {
            position_x = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(800))) + 240.0);
            position_y = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(250))) + 100.0);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3) {
                dispatch_character_wave_handle(13);
                const unsigned int mode = static_cast<unsigned int>(g_battle_difficulty);
                float parameters[4];
                float base;
                switch (mode) {
                default:
                    return;
                case 3: {
                    base = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                    for (float i = 0.0f; i < 8.0f; i += 1.0f) {
                        parameters[0] = static_cast<float>(i * 45.0 + base);
                        parameters[1] = 10.0f;
                        parameters[2] = 0.0f;
                        parameters[3] = 3.0f;
                        spawn_owned_object_via_manager(901, position_x, static_cast<float>(position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 4);
                    }
                    break;
                }
                case 2: {
                    base = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                    for (float i = 0.0f; i < 6.0f; i += 1.0f) {
                        parameters[0] = static_cast<float>(i * 60.0 + base);
                        parameters[1] = 10.0f;
                        parameters[2] = 0.0f;
                        parameters[3] = 2.0f;
                        spawn_owned_object_via_manager(901, position_x, static_cast<float>(position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 4);
                    }
                    break;
                }
                case 1: {
                    base = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                    for (float i = 0.0f; i < 4.0f; i += 1.0f) {
                        parameters[0] = static_cast<float>(i * 90.0 + base);
                        parameters[1] = 10.0f;
                        parameters[2] = 0.0f;
                        parameters[3] = 2.0f;
                        spawn_owned_object_via_manager(901, position_x, static_cast<float>(position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 4);
                    }
                    break;
                }
                case 0: {
                    base = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                    for (float i = 0.0f; i < 3.0f; i += 1.0f) {
                        parameters[0] = static_cast<float>(i * 120.0 + base);
                        parameters[1] = 10.0f;
                        parameters[2] = 0.0f;
                        parameters[3] = 1.0f;
                        spawn_owned_object_via_manager(901, position_x, static_cast<float>(position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 4);
                    }
                    break;
                }
                }
        }
        return;
        case CAST_STORY_BOUNDARY_PATTERN:
        if (advance_frame_and_dispatch())
            set_action(700);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = static_cast<float>((640.0 - position_x) / 60.0 * facing);
            velocity_y = 17.5f;
            acceleration_y = 0.45f;
        }
        if (sequence_index == 1 || sequence_index == 2)
            velocity_y -= acceleration_y;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3) {
            position_x = 640.0f;
            dispatch_character_wave_handle(9);
            zero_velocity_acceleration();
            if (730 == 730) {
                float parameters[3] = {0.0f, 0.0f, 0.0f};
                spawn_owned_object_via_manager(STORY_BOUNDARY_PATTERN, position_x, static_cast<float>(position_y + 100.0),
                    1, 1, reinterpret_cast<const unsigned *>(parameters), 3);
                if (g_battle_difficulty == 2 || g_battle_difficulty == 3) {
                    parameters[0] = 0.0f;
                    parameters[1] = 0.0f;
                    parameters[2] = 1.0f;
                    spawn_owned_object_via_manager(STORY_BOUNDARY_PATTERN, position_x, static_cast<float>(position_y + 100.0),
                        -1, 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            } else {
                float parameters[3] = {0.0f, 1.0f, 0.0f};
                spawn_owned_object_via_manager(905, position_x, static_cast<float>(position_y + 100.0),
                    1, 1, reinterpret_cast<const unsigned *>(parameters), 3);
                parameters[0] = 0.0f; parameters[1] = -1.5f; parameters[2] = 0.0f;
                spawn_owned_object_via_manager(906, position_x, static_cast<float>(position_y + 100.0),
                    1, 1, reinterpret_cast<const unsigned *>(parameters), 3);
                parameters[0] = 0.0f; parameters[1] = 2.0f; parameters[2] = 0.0f;
                spawn_owned_object_via_manager(907, position_x, static_cast<float>(position_y + 100.0),
                    1, 1, reinterpret_cast<const unsigned *>(parameters), 3);
                parameters[0] = 0.0f; parameters[1] = -2.5f; parameters[2] = 0.0f;
                spawn_owned_object_via_manager(908, position_x, static_cast<float>(position_y + 100.0),
                    1, 1, reinterpret_cast<const unsigned *>(parameters), 3);
            }
        }
        if (sequence_index == 4 && sequence_time >= 60) {
            if (730 == 760)
                work_short_3 = 0;
            next_sequence_block();
            return;
        }
        if (730 == 730) {
            if (sequence_index == 5) {
                const unsigned int mode = static_cast<unsigned int>(g_battle_difficulty);
                if (mode > 3)
                    return;
                float parameters[3];
                switch (mode) {
                case 0:
                    if (sequence_time % 8 == 0) {
                        parameters[0] = work_float_0;
                        parameters[1] = 4.0f;
                        parameters[2] = 2.0f;
                        spawn_owned_object_via_manager(STORY_BOUNDARY_PATTERN,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                * 100.0 * facing + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                * 100.0 + position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    break;
                case 1:
                    if (sequence_time % 6 == 0) {
                        parameters[0] = work_float_0;
                        parameters[1] = 4.0f;
                        parameters[2] = 2.0f;
                        spawn_owned_object_via_manager(STORY_BOUNDARY_PATTERN,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                * 100.0 * facing + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                * 100.0 + position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    break;
                case 2:
                    if (sequence_time % 5 == 0) {
                        parameters[0] = work_float_0;
                        parameters[1] = static_cast<float>(4.0
                            - static_cast<float>(static_cast<unsigned int>(selector_random_roll(5))) * static_cast<double>(0.1f));
                        parameters[2] = 2.0f;
                        spawn_owned_object_via_manager(STORY_BOUNDARY_PATTERN,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                * 100.0 * facing + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                * 100.0 + position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    break;
                case 3:
                    if (sequence_time % 4 == 0) {
                        const double angle = static_cast<double>(work_float_0) + 7.0;
                        parameters[0] = static_cast<float>(angle - static_cast<float>(static_cast<unsigned int>(selector_random_roll(14))));
                        parameters[1] = static_cast<float>(4.0
                            - static_cast<float>(static_cast<unsigned int>(selector_random_roll(10))) * static_cast<double>(0.1f));
                        parameters[2] = 2.0f;
                        spawn_owned_object_via_manager(STORY_BOUNDARY_PATTERN,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                * 100.0 * facing + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                * 100.0 + position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    break;
                }
                work_float_0 = static_cast<float>(work_float_0 + 2.0);
            }
        } else if (sequence_index == 5) {
            if (work_short_3 > 0) {
                work_short_3 = static_cast<short>(work_short_3 - 1);
                melee_invulnerable_time = 3;
                bullet_invulnerable_time = 3;
            }
            if (work_short_4 == 0 && attack_state.health <= 7500) {
                work_short_4 = 1;
                work_short_3 = 120;
            }
            if (work_short_4 == 1 && attack_state.health <= 5000) {
                work_short_4 = 2;
                work_short_3 = 120;
            }
            if (work_short_4 == 2 && attack_state.health <= 2500) {
                work_short_4 = 3;
                work_short_3 = 120;
            }
        } else {
            work_short_3 = 3;
        }
        return;
        case 740: {
        if (sequence_index == 1) {
            int cadence;
            int limit;
            int duration;
            switch (g_battle_difficulty) {
            case 3:
                cadence = 5;
                limit = 14;
                duration = 80;
                break;
            case 2:
                cadence = 6;
                limit = 11;
                duration = 80;
                break;
            case 1:
                cadence = 8;
                limit = 8;
                duration = 80;
                break;
            case 0:
                cadence = 10;
                limit = 6;
                duration = 80;
                break;
            }
            if (sequence_time % cadence == 0 && limit > work_short_0) {
                dispatch_character_wave_handle(8);
                float parameters[3];
                parameters[0] = static_cast<float>(10.0 - static_cast<float>(static_cast<unsigned int>(selector_random_roll(200))));
                parameters[1] = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(30))) + 15.0);
                parameters[2] = static_cast<float>(work_short_0 % 3);
                spawn_owned_object_via_manager(903,
                    static_cast<float>(static_cast<float>(facing * 18) + position_x),
                    static_cast<float>(position_y + 120.0),
                    static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                work_short_0 = static_cast<short>(work_short_0 + 1);
            }
            if (sequence_time > duration) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 6) {
            int cutoff;
            switch (g_battle_difficulty) {
            case 3: cutoff = 30; break;
            case 2: cutoff = 50; break;
            case 1: case 0: cutoff = 60; break;
            }
            if (sequence_time >= cutoff) {
                next_sequence_block();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(700);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 6)
            dispatch_character_wave_handle(2);
        return;
    }
        case 760:
        if (advance_frame_and_dispatch())
            set_action(700);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = static_cast<float>((640.0 - position_x) / 60.0 * facing);
            velocity_y = 17.5f;
            acceleration_y = 0.45f;
        }
        if (sequence_index == 1 || sequence_index == 2)
            velocity_y -= acceleration_y;
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 3) {
            position_x = 640.0f;
            dispatch_character_wave_handle(9);
            zero_velocity_acceleration();
            if (760 == 730) {
                float parameters[3] = {0.0f, 0.0f, 0.0f};
                spawn_owned_object_via_manager(STORY_BOUNDARY_PATTERN, position_x, static_cast<float>(position_y + 100.0),
                    1, 1, reinterpret_cast<const unsigned *>(parameters), 3);
                if (g_battle_difficulty == 2 || g_battle_difficulty == 3) {
                    parameters[0] = 0.0f;
                    parameters[1] = 0.0f;
                    parameters[2] = 1.0f;
                    spawn_owned_object_via_manager(STORY_BOUNDARY_PATTERN, position_x, static_cast<float>(position_y + 100.0),
                        -1, 1, reinterpret_cast<const unsigned *>(parameters), 3);
                }
            } else {
                float parameters[3] = {0.0f, 1.0f, 0.0f};
                spawn_owned_object_via_manager(905, position_x, static_cast<float>(position_y + 100.0),
                    1, 1, reinterpret_cast<const unsigned *>(parameters), 3);
                parameters[0] = 0.0f; parameters[1] = -1.5f; parameters[2] = 0.0f;
                spawn_owned_object_via_manager(906, position_x, static_cast<float>(position_y + 100.0),
                    1, 1, reinterpret_cast<const unsigned *>(parameters), 3);
                parameters[0] = 0.0f; parameters[1] = 2.0f; parameters[2] = 0.0f;
                spawn_owned_object_via_manager(907, position_x, static_cast<float>(position_y + 100.0),
                    1, 1, reinterpret_cast<const unsigned *>(parameters), 3);
                parameters[0] = 0.0f; parameters[1] = -2.5f; parameters[2] = 0.0f;
                spawn_owned_object_via_manager(908, position_x, static_cast<float>(position_y + 100.0),
                    1, 1, reinterpret_cast<const unsigned *>(parameters), 3);
            }
        }
        if (sequence_index == 4 && sequence_time >= 60) {
            if (760 == 760)
                work_short_3 = 0;
            next_sequence_block();
            return;
        }
        if (760 == 730) {
            if (sequence_index == 5) {
                const unsigned int mode = static_cast<unsigned int>(g_battle_difficulty);
                if (mode > 3)
                    return;
                float parameters[3];
                switch (mode) {
                case 0:
                    if (sequence_time % 8 == 0) {
                        parameters[0] = work_float_0;
                        parameters[1] = 4.0f;
                        parameters[2] = 2.0f;
                        spawn_owned_object_via_manager(STORY_BOUNDARY_PATTERN,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                * 100.0 * facing + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                * 100.0 + position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    break;
                case 1:
                    if (sequence_time % 6 == 0) {
                        parameters[0] = work_float_0;
                        parameters[1] = 4.0f;
                        parameters[2] = 2.0f;
                        spawn_owned_object_via_manager(STORY_BOUNDARY_PATTERN,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                * 100.0 * facing + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                * 100.0 + position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    break;
                case 2:
                    if (sequence_time % 5 == 0) {
                        parameters[0] = work_float_0;
                        parameters[1] = static_cast<float>(4.0
                            - static_cast<float>(static_cast<unsigned int>(selector_random_roll(5))) * static_cast<double>(0.1f));
                        parameters[2] = 2.0f;
                        spawn_owned_object_via_manager(STORY_BOUNDARY_PATTERN,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                * 100.0 * facing + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                * 100.0 + position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    break;
                case 3:
                    if (sequence_time % 4 == 0) {
                        const double angle = static_cast<double>(work_float_0) + 7.0;
                        parameters[0] = static_cast<float>(angle - static_cast<float>(static_cast<unsigned int>(selector_random_roll(14))));
                        parameters[1] = static_cast<float>(4.0
                            - static_cast<float>(static_cast<unsigned int>(selector_random_roll(10))) * static_cast<double>(0.1f));
                        parameters[2] = 2.0f;
                        spawn_owned_object_via_manager(STORY_BOUNDARY_PATTERN,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-parameters[0])
                                * 100.0 * facing + position_x),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-parameters[0])
                                * 100.0 + position_y + 100.0),
                            static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(parameters), 3);
                    }
                    break;
                }
                work_float_0 = static_cast<float>(work_float_0 + 2.0);
            }
        } else if (sequence_index == 5) {
            if (work_short_3 > 0) {
                work_short_3 = static_cast<short>(work_short_3 - 1);
                melee_invulnerable_time = 3;
                bullet_invulnerable_time = 3;
            }
            if (work_short_4 == 0 && attack_state.health <= 7500) {
                work_short_4 = 1;
                work_short_3 = 120;
            }
            if (work_short_4 == 1 && attack_state.health <= 5000) {
                work_short_4 = 2;
                work_short_3 = 120;
            }
            if (work_short_4 == 2 && attack_state.health <= 2500) {
                work_short_4 = 3;
                work_short_3 = 120;
            }
        } else {
            work_short_3 = 3;
        }
        return;
        case 770:
        if (advance_frame_and_dispatch())
            set_action(700);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 7) {
            story_spell_result_eligible = 1;
            set_story_card_banner(-1);
            publish_texture_state(6, -1);
            restore_health_to_max();
            control_step = 0;
            control_phase = 1;
            control_word_1 = 0;
            control_delay = 0;
            control_word_0 = 0;
            dispatch_indexed_event_member(23);
        }
        return;
        case 795:
        if (sequence_index == 0) {
            if (795 == 795)
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.3f));
            else
                velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(1);
                if (795 != 795) {
                    dispatch_indexed_event_member(30);
                    position_x = 795 == 797 ? 480.0f : 800.0f;
                }
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(795 == 797 ? 0 : 700);
        return;

        case 797:
        if (sequence_index == 0) {
            if (797 == 795)
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.3f));
            else
                velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(1);
                if (797 != 795) {
                    dispatch_indexed_event_member(30);
                    position_x = 797 == 797 ? 480.0f : 800.0f;
                }
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(797 == 797 ? 0 : 700);
        return;

        case 798:
        if (sequence_index == 0) {
            if (798 == 795)
                velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.3f));
            else
                velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(1);
                if (798 != 795) {
                    dispatch_indexed_event_member(30);
                    position_x = 798 == 797 ? 480.0f : 800.0f;
                }
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(798 == 797 ? 0 : 700);
        return;

        default:
        update_common_action_state();
        return;
    }
    advance_frame_and_dispatch();

}
