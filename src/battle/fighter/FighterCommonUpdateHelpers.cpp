#include "battle/collision/Collision.hpp"
#include "battle/SharedBattleRuntime.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "battle/fighter/FighterCommonUpdateHelpers.hpp"

namespace th105 {

// The random retreat reads the fighter's vtable before rolling, which a
// plain virtual call (arguments first) does not do.
typedef void (__thiscall *SetFighterAction)(Character *fighter, int action);

bool __fastcall is_in_basic_movement_range(Character *fighter)
{
    return fighter->current_action < FighterHitReactionFirst;
}

void __fastcall update_air_recovery(Character *fighter)
{
    if ((fighter->attack_state.collision_frame->state_flags & PatSuppressAirRecovery) != 0 ||
        fighter->limit >= 100 ||
        fighter->attack_state.health <= 0 ||
        static_cast<unsigned char>(is_y_at_or_below_stage_surface(fighter))) {
        return;
    }
    if (fighter->untech_time != 0) {
        --fighter->untech_time;
        return;
    }
    if (fighter->input_binding == 0 && fighter->fighter_category == FighterCategoryPracticeDummy) {
        switch (g_practice_settings->air_recovery) {
        case PracticeRecoveryForward:
            fighter->limit = 0;
            update_fighter_facing_from_other_x(fighter);
            fighter->set_action(FighterAirRecoverForward);
            return;
        case PracticeRecoveryBackward:
            fighter->limit = 0;
            update_fighter_facing_from_other_x(fighter);
            fighter->set_action(FighterAirRecoverBackward);
            return;
        case PracticeRecoveryRandom: {
            fighter->limit = 0;
            update_fighter_facing_from_other_x(fighter);
            void **vtable = *reinterpret_cast<void ***>(fighter);
            const int next_action = selector_random_roll(2) + FighterAirRecoverForward;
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
        if (fighter->facing *
                fighter->input_horizontal > 0) {
            fighter->set_action(FighterAirRecoverForward);
            return;
        }
        fighter->set_action(FighterAirRecoverBackward);
    }
}

} // namespace th105
