#pragma once
#include "audio/IndexedSoundEvents.hpp"

#include "battle/effects/BattleEnvironment.hpp"

#include "battle/BattleManagerBase.hpp"
#include "battle/GameMode.hpp"
#include "battle/animation/PatResourceContracts.hpp"
#include "battle/fighter/FighterInputSnapshot.hpp"
#include "battle/spell/SpellData.hpp"
#include "battle/spell/SpellRuntime.hpp"
#include "battle/animation/AttackObject.hpp"
#include "characters/Character.hpp"

namespace th105 {

class Character;
struct WorldAabb;

void __fastcall release_owned_pointer_buffer(void *buffer);

struct CInfoManagerBase;
extern CInfoManagerBase *g_info_manager;


typedef char Fighter_spell_owner_layout[
    sizeof(SpellDeck) == 0x68 &&
    offsetof(Character, spell_deck) == 0x4f0 &&
    offsetof(Character, card_gauge) == 0x558 &&
    offsetof(Character, hand) == 0x55c ? 1 : -1];

bool __fastcall update_fighter_facing_from_other_x(Character *fighter);

void __fastcall clear_fighter_attack_input(CBattleManagerBase *context);
void __fastcall clear_fighter_input(CBattleManagerBase *context);
float __fastcall stage_surface_height_at_x(::AnimationObject *object);
int __fastcall is_y_at_or_below_stage_surface(::AnimationObject *object);
void __fastcall prepare_collision_geometry_from_frame(::AttackObject *object);

// The selector's integer result drives the battle manager's guard dispatch.
enum GuardOutcome {
    GuardNone = 0,
    GuardStanding = 1,
    GuardStandingWrongStance = 2,
    GuardCrouching = 3,
    GuardCrouchingWrongStance = 4,
    GuardAirborne = 5,
    GuardWithoutActionChange = 6,
};

struct WorldAabb {
    float left;
    float top;
    float right;
    float bottom;
};

} // namespace th105
