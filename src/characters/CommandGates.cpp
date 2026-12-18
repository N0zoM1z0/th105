#include "CommandGates.hpp"

#include "battle/Collision.hpp"
#include "battle/SpellRuntime.hpp"

namespace th105 {

void __fastcall initialize_fighter_phase_631e0(Fighter *fighter);

namespace {

typedef void (__thiscall *SetFighterAction)(Fighter *, int);

struct FighterActionRepeatView {
    virtual void slot_00();
    virtual void slot_04();
    virtual void set_action(int action);
    unsigned char unknown_004[0x47b];
    unsigned char repeat_count_47f;
};

__forceinline void set_fighter_action(Fighter *fighter, int action)
{
    void **const vtable = *reinterpret_cast<void ***>(fighter);
    reinterpret_cast<SetFighterAction>(vtable[2])(fighter, action);
}

__forceinline int &field_int(Fighter *fighter, unsigned offset)
{
    return *reinterpret_cast<int *>(
        reinterpret_cast<unsigned char *>(fighter) + offset);
}

__forceinline unsigned char &field_byte(Fighter *fighter, unsigned offset)
{
    return *(reinterpret_cast<unsigned char *>(fighter) + offset);
}

__forceinline float &field_float(Fighter *fighter, unsigned offset)
{
    return *reinterpret_cast<float *>(
        reinterpret_cast<unsigned char *>(fighter) + offset);
}

} // namespace

unsigned char Fighter::try_dispatch_signed_gate_actions_208_210()
{
    if (input_vertical < 0) {
        int const product =
            input_horizontal * static_cast<signed char>(facing);
        if (product > 0) {
            initialize_fighter_phase_631e0(this);
            set_fighter_action(this, 209);
            return 1;
        }
        if (product < 0) {
            initialize_fighter_phase_631e0(this);
            set_fighter_action(this, 210);
            return 1;
        }
        if (input_horizontal == 0) {
            initialize_fighter_phase_631e0(this);
            set_fighter_action(this, 208);
            return 1;
        }
    }
    return 0;
}

unsigned char Fighter::try_dispatch_flagged_gate_actions_220_224()
{
    if ((field_int(this, 0x724) & 0x20) == 0 ||
        field_byte(this, 0x75a) != 0 ||
        current_action < 150 || current_action > 157 ||
        (max_spirit < 200 && weather != 0)) {
        return 0;
    }

    if (input_vertical > 0) {
        int const command_value = input_horizontal;
        int const product =
            static_cast<signed char>(facing) * command_value;
        if (product <= 0) {
            if (product < 0) {
                initialize_fighter_phase_631e0(this);
                set_fighter_action(this, 222);
                if (weather != 0) {
                    crush_spirit_orbs(1);
                    return 1;
                }
                goto positive_success;
            }
            if (command_value != 0) {
                return 0;
            }
        }
        initialize_fighter_phase_631e0(this);
        set_fighter_action(this, 220);
        if (weather != 0) {
            crush_spirit_orbs(1);
        }
positive_success:
        return 1;
    }

    if (static_cast<signed char>(facing) * input_horizontal > 0) {
        initialize_fighter_phase_631e0(this);
        set_fighter_action(this, 223);
    } else {
        initialize_fighter_phase_631e0(this);
        set_fighter_action(this, 224);
    }

    if (weather != 0) {
        crush_spirit_orbs(1);
    }
    return 1;
}

unsigned char Fighter::try_dispatch_flagged_gate_actions_225_226()
{
    if ((field_int(this, 0x724) & 0x20) != 0 &&
        field_byte(this, 0x75a) == 0 &&
        current_action == 158 &&
        (max_spirit >= 200 || weather == 0)) {
        int const product =
            static_cast<signed char>(facing) * input_horizontal;
        if (product > 0) {
            initialize_fighter_phase_631e0(this);
            set_fighter_action(this, 226);
            if (weather != 0) {
                crush_spirit_orbs(1);
            }
            return 1;
        }

        initialize_fighter_phase_631e0(this);
        set_fighter_action(this, 225);
        if (weather != 0) {
            crush_spirit_orbs(1);
        }
        return 1;
    }
    return 0;
}

void Fighter::set_action_and_finalize_command(
    int action_id,
    int window_value)
{
    if (window_value >= 10) {
        combo_modifiers |= 0x10;
    }
    set_fighter_action(this, action_id);
    initialize_fighter_phase_631e0(this);
    *reinterpret_cast<float *>(
        reinterpret_cast<unsigned char *>(this) + 0x12c) = 0.0f;
}

short Fighter::lookup_command_gate_value(short command_key)
{
    int const signed_command_key = command_key;
    return (*reinterpret_cast<CommandGateMap **>(
        reinterpret_cast<unsigned char *>(this) + 0x160))->find(
            signed_command_key)->second->field_10;
}

unsigned char Fighter::try_dispatch_threshold_gated_actions_208_210(
    int window_value,
    int bypass_window_gate)
{
    if (((field_byte(this, 0x724) & 0x04) != 0 ||
         (static_cast<unsigned>(input_d) > 0 &&
          input_vertical < 0 && input_horizontal == 0) ||
         (input_vertical < 0 && input_horizontal == 0 && window_value >= 40)) &&
        (window_value <= lookup_command_gate_value(208) ||
         bypass_window_gate != 0)) {
        short const state = current_action;
        if ((state > 299 && collision_result != 0 && collision_result != 3) ||
            state < 300) {
            initialize_fighter_phase_631e0(this);
            set_fighter_action(this, 208);
            return 1;
        }
    }

    if (((field_byte(this, 0x724) & 0x10) != 0 ||
         (static_cast<unsigned>(input_d) > 0 && input_vertical < 0 &&
          input_horizontal * static_cast<signed char>(facing) > 0) ||
         (input_vertical < 0 &&
          input_horizontal * static_cast<signed char>(facing) > 0 &&
          window_value >= 40)) &&
        (window_value <= lookup_command_gate_value(209) ||
         bypass_window_gate != 0)) {
        short const state = current_action;
        if ((state > 299 && collision_result != 0 && collision_result != 3) ||
            state < 300) {
            initialize_fighter_phase_631e0(this);
            set_fighter_action(this, 209);
            return 1;
        }
    }

    if (((field_byte(this, 0x724) & 0x08) != 0 ||
         (static_cast<unsigned>(input_d) > 0 && input_vertical < 0 &&
          input_horizontal * static_cast<signed char>(facing) < 0) ||
         (input_vertical < 0 &&
          input_horizontal * static_cast<signed char>(facing) < 0 &&
          window_value >= 40)) &&
        (window_value <= lookup_command_gate_value(210) ||
         bypass_window_gate != 0)) {
        short const state = current_action;
        if ((state > 299 && collision_result != 0 && collision_result != 3) ||
            state < 300) {
            initialize_fighter_phase_631e0(this);
            set_fighter_action(this, 210);
            return 1;
        }
    }
    return 0;
}

unsigned char Fighter::try_dispatch_mirrored_gate_actions_200_201(
    int window_value,
    int action_201_override)
{
    int const first_flags = field_int(this, 0x724);
    if ((((first_flags & 1) != 0 && facing == 1) ||
         ((first_flags & 2) != 0 && facing == 0xff) ||
         (static_cast<unsigned>(input_d) > 0 && input_vertical == 0 &&
          input_horizontal * static_cast<signed char>(facing) > 0)) &&
        current_action != 204 &&
        window_value <= lookup_command_gate_value(200)) {
        short const state = current_action;
        if ((state > 299 && collision_result != 0 && collision_result != 3) ||
            state < 300) {
            initialize_fighter_phase_631e0(this);
            set_fighter_action(this, 200);
            return 1;
        }
    }

    int const second_flags = field_int(this, 0x724);
    if ((((second_flags & 2) != 0 && facing == 1) ||
         ((second_flags & 1) != 0 && facing == 0xff) ||
         (static_cast<unsigned>(input_d) > 0 && input_vertical == 0 &&
          input_horizontal * static_cast<signed char>(facing) < 0)) &&
        (window_value <= lookup_command_gate_value(201) ||
         action_201_override != 0)) {
        short const state = current_action;
        if ((state > 299 && collision_result != 0 && collision_result != 3) ||
            state < 300) {
            initialize_fighter_phase_631e0(this);
            set_fighter_action(this, 201);
            return 1;
        }
    }
    return 0;
}

unsigned char Fighter::try_dispatch_action_202(
    int window_value,
    int bypass_window_gate,
    int repeat_limit,
    int same_action_minimum)
{
    if (static_cast<signed char>(field_byte(this, 0x47f)) >= repeat_limit ||
        (current_action == 202 &&
         *reinterpret_cast<short *>(
             reinterpret_cast<unsigned char *>(this) + 0x13e) <
             same_action_minimum)) {
        return 0;
    }

    int const flags = field_int(this, 0x724);
    if ((((flags & 1) == 0 || facing != 1) &&
         ((flags & 2) == 0 || facing != 0xff)) ||
        (window_value > lookup_command_gate_value(202) &&
         bypass_window_gate == 0) ||
        (!(velocity_y <= 0.0f) && !(position_y > 100.0))) {
        return 0;
    }

    short const state = current_action;
    if ((state <= 299 || collision_result == 0 || collision_result == 3) &&
        state >= 300) {
        return 0;
    }

    initialize_fighter_phase_631e0(this);
    FighterActionRepeatView *const action_view =
        reinterpret_cast<FighterActionRepeatView *>(this);
    ++action_view->repeat_count_47f;
    action_view->set_action(202);
    return 1;
}

unsigned char Fighter::try_dispatch_action_203(
    int window_value,
    int bypass_window_gate,
    int repeat_limit,
    int same_action_minimum)
{
    if (static_cast<signed char>(field_byte(this, 0x47f)) >= repeat_limit ||
        (current_action == 203 &&
         *reinterpret_cast<short *>(
             reinterpret_cast<unsigned char *>(this) + 0x13e) <
             same_action_minimum)) {
        return 0;
    }

    int const flags = field_int(this, 0x724);
    if ((((flags & 2) == 0 || facing != 1) &&
         ((flags & 1) == 0 || facing != 0xff)) ||
        (window_value > lookup_command_gate_value(203) &&
         bypass_window_gate == 0) ||
        (!(velocity_y <= 0.0f) && !(position_y > 100.0))) {
        return 0;
    }

    short const state = current_action;
    if ((state <= 299 || collision_result == 0 || collision_result == 3) &&
        state >= 300) {
        return 0;
    }

    initialize_fighter_phase_631e0(this);
    FighterActionRepeatView *const action_view =
        reinterpret_cast<FighterActionRepeatView *>(this);
    ++action_view->repeat_count_47f;
    action_view->set_action(203);
    return 1;
}

unsigned char Fighter::try_dispatch_action_214_with_direction_angle(
    int window_value,
    int bypass_window_gate,
    int maximum_count)
{
    if (static_cast<signed char>(field_byte(this, 0x47f)) >= maximum_count ||
        static_cast<unsigned>(input_d) < 1 ||
        (input_horizontal == 0 && input_vertical == 0) ||
        (!(velocity_y <= 0.0f) && !(position_y > 100.0)) ||
        (window_value > lookup_command_gate_value(214) &&
         bypass_window_gate == 0) ||
        ((current_action <= 299 || collision_result == 0 || collision_result == 3) &&
         current_action >= 300)) {
        return 0;
    }

    int const vertical = input_vertical;
    if (vertical > 0) {
        int const horizontal =
            input_horizontal * static_cast<signed char>(facing);
        if (horizontal > 0) {
            field_float(this, 0x740) = -45.0f;
        }
        if (horizontal < 0) {
            field_float(this, 0x740) = -135.0f;
        }
        if (horizontal == 0) {
            field_float(this, 0x740) = -90.0f;
        }
    }
    if (vertical < 0) {
        int const horizontal =
            input_horizontal * static_cast<signed char>(facing);
        if (horizontal > 0) {
            field_float(this, 0x740) = 45.0f;
        }
        if (horizontal < 0) {
            field_float(this, 0x740) = 135.0f;
        }
        if (horizontal == 0) {
            field_float(this, 0x740) = 90.0f;
        }
    }
    if (vertical == 0) {
        int const horizontal =
            input_horizontal * static_cast<signed char>(facing);
        if (horizontal > 0) {
            field_float(this, 0x740) = 0.0f;
        }
        if (horizontal < 0) {
            field_float(this, 0x740) = 180.0f;
        }
        if (horizontal == 0) {
            field_float(this, 0x740) = 0.0f;
        }
    }

    initialize_fighter_phase_631e0(this);
    SetFighterAction const action =
        reinterpret_cast<SetFighterAction>(
            (*reinterpret_cast<void ***>(this))[2]);
    ++field_byte(this, 0x47f);
    action(this, 214);
    return 1;
}

unsigned char Fighter::try_dispatch_front_word_actions_690_696(
    int window_value)
{
    PatGroup *found =
        (*reinterpret_cast<CommandGateMap **>(
            reinterpret_cast<unsigned char *>(this) + 0x160))->find(690)->second;

    if (window_value <= found->field_10 &&
        sequence_controller_55c.entry_at_checked(0)->record_id_00 >= 100 &&
        sequence_controller_55c.entry_at_checked(0)->record_id_00 <= 199) {
        short const state = current_action;
        if ((state > 299 && collision_result != 0 && collision_result != 3) ||
            state < 300) {
            initialize_fighter_phase_631e0(this);
            set_fighter_action(this, 690);
            return 1;
        }
    }

    found = (*reinterpret_cast<CommandGateMap **>(
        reinterpret_cast<unsigned char *>(this) + 0x160))->find(691)->second;

    if (window_value <= found->field_10 &&
        sequence_controller_55c.entry_at_checked(0)->record_id_00 == 0) {
        short const state = current_action;
        if ((state > 299 && collision_result != 0 && collision_result != 3) ||
            state < 300) {
            initialize_fighter_phase_631e0(this);
            set_fighter_action(this, 691);
            return 1;
        }
    }

    found = (*reinterpret_cast<CommandGateMap **>(
        reinterpret_cast<unsigned char *>(this) + 0x160))->find(695)->second;

    if (window_value <= found->field_10 &&
        sequence_controller_55c.entry_at_checked(0)->record_id_00 == 1) {
        short const state = current_action;
        if ((state > 299 && collision_result != 0 && collision_result != 3) ||
            state < 300) {
            initialize_fighter_phase_631e0(this);
            set_fighter_action(this, 695);
            return 1;
        }
    }

    if (window_value <= lookup_command_gate_value(696) &&
        sequence_controller_55c.entry_at_checked(0)->record_id_00 == 2) {
        if (current_action >= 150 && current_action <= 157 &&
            ((current_action > 299 && collision_result != 0 && collision_result != 3) ||
                current_action < 300)) {
            initialize_fighter_phase_631e0(this);
            set_fighter_action(this, 696);
            return 1;
        }
    }

    if (window_value <= lookup_command_gate_value(692) &&
        sequence_controller_55c.entry_at_checked(0)->record_id_00 == 3) {
        short const state = current_action;
        if ((state > 299 && collision_result != 0 && collision_result != 3) ||
            state < 300) {
            initialize_fighter_phase_631e0(this);
            set_fighter_action(this, 692);
            return 1;
        }
    }

    if (window_value <= lookup_command_gate_value(693) &&
        sequence_controller_55c.entry_at_checked(0)->record_id_00 == 4) {
        short const state = current_action;
        if ((state > 299 && collision_result != 0 && collision_result != 3) ||
            state < 300) {
            initialize_fighter_phase_631e0(this);
            set_fighter_action(this, 693);
            return 1;
        }
    }

    if (window_value <= lookup_command_gate_value(694) &&
        sequence_controller_55c.entry_at_checked(0)->record_id_00 == 5) {
        short const state = current_action;
        if ((state > 299 && collision_result != 0 && collision_result != 3) ||
            state < 300) {
            initialize_fighter_phase_631e0(this);
            set_fighter_action(this, 694);
            return 1;
        }
    }
    return 0;
}

} // namespace th105
