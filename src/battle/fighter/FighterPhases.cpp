#include "FighterPhaseContext.hpp"
#include "characters/Character.hpp"
#include "characters/CharacterObjectManager.hpp"
#include <vector>

namespace th105 {

void __fastcall integrate_and_clamp_fighter_position(Character *fighter);
void __fastcall run_common_character_update(Character *fighter);
void __fastcall process_fighter_transient_status(Character *fighter);
void __fastcall decrement_fighter_timers_and_cleanup(Character *fighter);

void __fastcall run_active_character_and_owned_object_callbacks(
    void *raw_context)
{
    FighterPhaseContext *context =
        static_cast<FighterPhaseContext *>(raw_context);

    unsigned index;
    for (index = 0; index < context->fighters.size(); ++index) {
        context->fighters[index]->update_shared_state();
    }
    for (index = 0; index < context->fighters.size(); ++index) {
        context->fighters[index]->object_manager->invoke_slot_40_each();
    }
    for (index = 0; index < context->fighters.size(); ++index) {
        context->fighters[index]->update_slot_28();
    }
    for (index = 0; index < context->fighters.size(); ++index) {
        run_common_character_update(context->fighters[index]);
    }
    for (index = 0; index < context->fighters.size(); ++index) {
        context->fighters[index]->object_manager->update_objects();
    }
}

void __fastcall commit_fighter_physics_status_timers(void *raw_context)
{
    FighterPhaseContext *context =
        static_cast<FighterPhaseContext *>(raw_context);

    unsigned index;
    for (index = 0; index < context->fighters.size(); ++index) {
        integrate_and_clamp_fighter_position(context->fighters[index]);
    }
    for (index = 0; index < context->fighters.size(); ++index) {
        process_fighter_transient_status(context->fighters[index]);
    }
    for (index = 0; index < context->fighters.size(); ++index) {
        decrement_fighter_timers_and_cleanup(context->fighters[index]);
    }
}

} // namespace th105
