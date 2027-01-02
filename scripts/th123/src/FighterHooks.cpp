// Slots of th123's vtables lead here. Each function runs what the stronger
// fighters of this repository add, and leaves the rest to th123's own code:
// its new skills, cards and systems stay as they are.
#include "battle/WeatherIds.hpp"
#include "battle/collision/Collision.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/fighter/FighterInitialization.hpp"
#include "characters/FighterInputHistory.hpp"
#include "characters/InputPolicyMacros.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/patchouli/PatchouliPlus.hpp"
#include "characters/sakuya/SakuyaActions.hpp"
#include "characters/sakuya/SakuyaPlus.hpp"
#include "th123/ObjectFields.hpp"

using namespace th105;

// th123's own functions; the addresses are in symbols.py.
void __fastcall original_sakuya_update_action(Sakuya *self);
void __fastcall original_sakuya_finalize_action(Sakuya *self);
void __fastcall original_sakuya_initialize_battle_state(Sakuya *self);
void __fastcall original_sakuya_choose_input_action(Sakuya *self);
void __fastcall original_sakuya_object_update_action(SakuyaObject *self);
void __fastcall original_sakuya_object_finalize_action(SakuyaObject *self);
void __fastcall original_patchouli_update_action(Patchouli *self);
void __fastcall original_patchouli_finalize_action(Patchouli *self);
void __fastcall original_patchouli_initialize_battle_state(Patchouli *self);
void __fastcall original_patchouli_choose_input_action(Patchouli *self);
void __fastcall original_patchouli_object_update_action(PatchouliObject *self);
void __fastcall original_patchouli_object_finalize_action(PatchouliObject *self);
unsigned char __fastcall original_build_command_flags(CharacterEx *self);

namespace th105 {
void separate_similar_commands(CharacterEx &fighter); // FighterCommandFlags.cpp
}

struct InputHistory {
    void assign_samples(unsigned count, short const &value);
};

namespace {

// Another fighter holds or stuns her (0x84C in th123).
bool is_held(CharacterEx const &fighter)
{
    return *reinterpret_cast<short const *>(reinterpret_cast<char const *>(&fighter) + 0x84C) != 0;
}

bool may_start_command(CharacterEx &fighter)
{
    short const current_action = fighter.current_action;
    AttackObjectState const &attack_state = fighter.attack_state;
    return (attack_state.collision_frame->state_flags & PatAllowFighterAttackInput) &&
           fighter.skill_and_card_lock_frames == 0 && !is_held(fighter) &&
           fighter.spirit >= 200 && is_y_at_or_below_stage_surface(&fighter) &&
           CANCEL_BY_HIT_ALLOWED;
}

// th123 appended sequences to some objects for its new skills. The earlier ones
// are those of TH10.5. 0: the object is not one of the changed knives or shots.
int shared_sequences(SakuyaObject const &object)
{
    switch (object.current_action) {
    case SakuyaObjectShot6B: return 8;
    case SakuyaObjectShotCA: return 4;
    case SakuyaObjectShot2C: return 4;
    case SakuyaObjectShotCB: return 5;
    case SakuyaObjectBounceNoBounce: return 4;
    case SakuyaObjectMagicStarSword: return 2;
    case SakuyaObjectPropellingSilver: return 5;
    case SakuyaObjectSquareRicochet: return 4;
    case SakuyaObjectRikenNoKen: return 4;
    case SakuyaObjectNightMistMurderer: return 8;
    case SakuyaObjectSilverBound: return 4;
    case SakuyaObjectEternalMeek: return 4;
    case SakuyaObjectLuminesRicochet: return 4;
    }
    return 0;
}

int shared_sequences(PatchouliObject const &object)
{
    switch (object.current_action) {
    case PatchouliObjectShot4B: return 4;
    case PatchouliObjectShotC: return 12;
    }
    return 0;
}

} // namespace

void __fastcall hook_reset_input_history(Character *fighter)
{
    // As in FighterInitialization.cpp: the directions count from the facing.
    int const forward = fighter->input_horizontal * fighter->facing;
    short sample = INPUT_SAMPLE_NEUTRAL;
    if (forward < 0)
        sample |= INPUT_SAMPLE_BACK;
    if (forward > 0)
        sample |= INPUT_SAMPLE_FORWARD;
    if (fighter->input_vertical < 0)
        sample |= INPUT_SAMPLE_UP;
    if (fighter->input_vertical > 0)
        sample |= INPUT_SAMPLE_DOWN;
    if (fighter->input_a > 0)
        sample |= INPUT_SAMPLE_A;
    if (fighter->input_b > 0)
        sample |= INPUT_SAMPLE_B;
    if (fighter->input_c > 0)
        sample |= INPUT_SAMPLE_C;
    if (fighter->input_d > 0)
        sample |= INPUT_SAMPLE_D;
    reinterpret_cast<InputHistory &>(fighter->input_history)
        .assign_samples(FIGHTER_INPUT_HISTORY_SAMPLES, sample);
}

void __fastcall th105::reset_input_history(Character *fighter) { hook_reset_input_history(fighter); }

unsigned char __fastcall hook_build_command_flags(CharacterEx *self)
{
    unsigned char const button = original_build_command_flags(self);
    separate_similar_commands(*self);
    return button;
}

// --- Sakuya ---------------------------------------------------------------------

namespace {

// The time moves, and Propelling Silver whose knives are ours as well.
bool is_own_action(short action)
{
    return action == SakuyaTimeSlow || action == SakuyaTimeStop ||
           action == SakuyaSkillPropellingSilver ||
           action == SakuyaSkillPropellingSilver + SkillStrong;
}

} // namespace

void __fastcall hook_sakuya_update_action(Sakuya *self)
{
    if (is_own_action(self->current_action)) {
        self->Sakuya::update_action();
    } else {
        original_sakuya_update_action(self);
        update_knife_time(*self);
    }
}

void __fastcall hook_sakuya_finalize_action(Sakuya *self)
{
    if (is_own_action(self->current_action)) {
        self->Sakuya::finalize_action();
    } else {
        draw_knife_style(*self);
        original_sakuya_finalize_action(self);
    }
}

void __fastcall hook_sakuya_initialize_battle_state(Sakuya *self)
{
    original_sakuya_initialize_battle_state(self);
    g_sakuya_knife_styles[self->player_index] = KnifeStyleSilver;
}

void __fastcall hook_sakuya_choose_input_action(Sakuya *self)
{
    short const window = self->attack_state.sequence_block->input_window_or_clash_rank;
    if (may_start_command(*self) && start_time_command(*self, window))
        return;
    // Propelling Silver is the default of its slot; the others need their cards.
    unsigned char &propelling_silver =
        reinterpret_cast<unsigned char &>(self->skill_levels[SakuyaLevelPropellingSilver]);
    unsigned char const level = propelling_silver;
    bool const no_card = self->skill_levels[SakuyaLevelCloseUpMagic] < 1 &&
                         self->skill_levels[SakuyaLevelPropellingSilver] < 1 &&
                         self->skill_levels[SakuyaLevelSlot0Form2] < 1;
    if (no_card)
        propelling_silver = 1;
    original_sakuya_choose_input_action(self);
    if (no_card && propelling_silver == 1)
        propelling_silver = level;
}

void __fastcall hook_sakuya_object_update_action(SakuyaObject *self)
{
    if (self->sequence_index < shared_sequences(*self))
        self->SakuyaObject::update_action();
    else
        original_sakuya_object_update_action(self);
}

void __fastcall hook_sakuya_object_finalize_action(SakuyaObject *self)
{
    reset_new_fields(self);
    int const shared = shared_sequences(*self); // other objects may have no parameters
    if (shared && self->spawn_params[SpawnParamVariant] < shared)
        self->SakuyaObject::finalize_action();
    else
        original_sakuya_object_finalize_action(self);
}

// --- Patchouli ------------------------------------------------------------------

namespace {

bool is_changed_cast(short action)
{
    switch (action) {
    case PatchouliSkillSummerRed:
    case PatchouliSkillSummerRed + SkillStrong:
    case PatchouliSkillSummerRed + SkillAirborne:
    case PatchouliSkillSummerRed + SkillAirborneStrong:
    case PatchouliSkillWinterElement:
    case PatchouliSkillWinterElement + SkillStrong:
    case PatchouliStonesShort:
    case PatchouliStonesLong:
        return true;
    }
    return false;
}

} // namespace

void __fastcall hook_patchouli_update_action(Patchouli *self)
{
    if (is_changed_cast(self->current_action)) {
        self->Patchouli::update_action();
        return;
    }
    watch_element_chain(*self);
    if (!self->attack_state.hit_stop && !self->attack_state.opponent->time_stop)
        advance_element_chain(*self);
    if (!g_element_chains[self->player_index].flare_running) {
        original_patchouli_update_action(self);
        return;
    }
    // The Royal Flare of a full chain is free, and the stones stay.
    signed char const cards = self->hand_count;
    short const stones = self->element_orb_ticks;
    if (self->sequence_index == 0 && self->sequence_time == 0)
        self->cut_in.start();
    self->hand_count = 0;
    original_patchouli_update_action(self);
    self->hand_count = cards;
    if (stones > 0)
        self->element_orb_ticks = stones - 1;
}

void __fastcall hook_patchouli_finalize_action(Patchouli *self)
{
    if (self->current_action == PatchouliStonesShort ||
        self->current_action == PatchouliStonesLong) {
        self->Patchouli::finalize_action();
    } else {
        begin_element_action(*self);
        original_patchouli_finalize_action(self);
    }
}

void __fastcall hook_patchouli_initialize_battle_state(Patchouli *self)
{
    original_patchouli_initialize_battle_state(self);
    g_element_chains[self->player_index].reset();
}

void __fastcall hook_patchouli_choose_input_action(Patchouli *self)
{
    short const window = self->attack_state.sequence_block->input_window_or_clash_rank;
    unsigned &flags = const_cast<CharacterFrameData *>(self->attack_state.collision_frame)->state_flags;
    unsigned const own_flags = flags;
    if (open_element_cancel(*self))
        flags |= PatAllowFighterAttackInput;
    if (!may_start_command(*self) || !start_stones_command(*self, window))
        original_patchouli_choose_input_action(self);
    flags = own_flags;
}

void __fastcall hook_patchouli_object_update_action(PatchouliObject *self)
{
    if (self->sequence_index < shared_sequences(*self)) {
        self->PatchouliObject::update_action();
        return;
    }
    // A stone flares up when its element is cast. th123 takes any action of the
    // last slot for earth, and these two are numbered there.
    short &action = self->owner_character->current_action;
    short const own_action = action;
    if (self->current_action == Patchouli::ELEMENT_ORB &&
        (action == PatchouliStonesShort || action == PatchouliStonesLong))
        action = PatchouliSpellPhilosophersStone;
    original_patchouli_object_update_action(self);
    action = own_action;
}

void __fastcall hook_patchouli_object_finalize_action(PatchouliObject *self)
{
    reset_new_fields(self);
    int const shared = shared_sequences(*self); // other objects may have no parameters
    if (shared && self->spawn_params[SpawnParamVariant] < shared)
        self->PatchouliObject::finalize_action();
    else
        original_patchouli_object_finalize_action(self);
}
