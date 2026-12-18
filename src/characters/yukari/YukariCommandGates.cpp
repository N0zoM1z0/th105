#include "Yukari.hpp"

namespace th105 {

void __fastcall initialize_fighter_phase_631e0(Fighter *fighter);

namespace {

typedef void (__thiscall *SetFighterAction)(Fighter *, int);

__forceinline void call_fighter_vslot(Fighter *fighter, int slot, int value)
{
    void **const vtable = *reinterpret_cast<void ***>(fighter);
    reinterpret_cast<SetFighterAction>(vtable[slot])(fighter, value);
}

} // namespace

unsigned char Yukari::try_dispatch_mirrored_gate_actions_200_201(
    int window_value,
    int action_201_override)
{
    int const first_flags = primary_command_flags;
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
            call_fighter_vslot(this, 2, 200);
            return 1;
        }
    }

    int const second_flags = primary_command_flags;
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
            call_fighter_vslot(this, 2, 201);
            if (static_cast<unsigned char>(classify_fighter_x_boundary()) ==
                facing) {
                call_fighter_vslot(this, 3, 4);
            }
            return 1;
        }
    }
    return 0;
}

} // namespace th105
