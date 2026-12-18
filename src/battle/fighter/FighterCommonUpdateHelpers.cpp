#include "battle/collision/Collision.hpp"

namespace th105 {

struct BattleInputGate;
extern BattleInputGate *g_battle_input_gate;

namespace {

struct FighterActionView {
    virtual void unknown_00();
    virtual void unknown_04();
    virtual void set_action(int action);
};

typedef void (__thiscall *SetFighterAction)(Character *fighter, int action);

} // namespace

int __cdecl selector_random_roll(int limit);

bool __fastcall is_state_13c_below_32(void *raw_fighter)
{
    Character *fighter = static_cast<Character *>(raw_fighter);
    return fighter->current_action < 0x32;
}

void __fastcall update_common_fighter_state_window(void *raw_fighter)
{
    Character *fighter = static_cast<Character *>(raw_fighter);
    if ((fighter->attack_state.collision_frame->flags_4c & 0x100000) != 0 ||
        fighter->limit >= 100 ||
        fighter->attack_state.health <= 0 ||
        static_cast<unsigned char>(is_y_at_or_below_stage_surface(fighter))) {
        return;
    }
    if (fighter->untech_time != 0) {
        --fighter->untech_time;
        return;
    }

    FighterActionView *action =
        reinterpret_cast<FighterActionView *>(fighter);
    if (fighter->input_binding == 0 && fighter->fighter_category == 3) {
        switch (*reinterpret_cast<int *>(
            reinterpret_cast<unsigned char *>(g_battle_input_gate) +
            0x28)) {
        case 0:
            fighter->limit = 0;
            update_fighter_facing_from_other_x(fighter);
            action->set_action(0xb4);
            return;
        case 1:
            fighter->limit = 0;
            update_fighter_facing_from_other_x(fighter);
            action->set_action(0xb5);
            return;
        case 2: {
            fighter->limit = 0;
            update_fighter_facing_from_other_x(fighter);
            void **vtable = *reinterpret_cast<void ***>(fighter);
            const int next_action = selector_random_roll(2) + 0xb4;
            reinterpret_cast<SetFighterAction>(vtable[2])(
                fighter, next_action);
            return;
        }
        default:
            return;
        }
    }

    if (fighter->input_horizontal != 0 &&
        (fighter->input_d | fighter->input_c |
         fighter->input_b | fighter->input_a) != 0) {
        fighter->limit = 0;
        update_fighter_facing_from_other_x(fighter);
        if (static_cast<signed char>(fighter->facing) *
                fighter->input_horizontal > 0) {
            action->set_action(0xb4);
            return;
        }
        action->set_action(0xb5);
    }
}

} // namespace th105
