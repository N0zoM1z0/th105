#pragma once
#include "audio/IndexedSoundEvents.hpp"

#include "battle/effects/BattleEnvironment.hpp"

#include "battle/BattleManagerBase.hpp"
#include "battle/GameMode.hpp"
#include "battle/animation/PatResourceContracts.hpp"
#include "battle/fighter/FighterInputSnapshot.hpp"
#include "battle/spell/SpellData.hpp"
#include "battle/spell/Spell.hpp"
#include "battle/animation/AttackObject.hpp"
#include "characters/Character.hpp"
#include "battle/BattleState.hpp"
#include "battle/StageGeometry.hpp"
#include "battle/collision/CollisionPreparation.hpp"
#include "battle/fighter/FighterFacing.hpp"
#include "battle/fighter/FighterGates.hpp"
#include "battle/fighter/FighterResets.hpp"

namespace th105 {

class Character;
struct WorldAabb;

void __fastcall release_owned_pointer_buffer(void *buffer);

struct CInfoManagerBase;

typedef char Fighter_spell_owner_layout[sizeof(SpellDeck) == 0x68 &&
                                                offsetof(Character, spell_deck) == 0x4f0 &&
                                                offsetof(Character, card_gauge) == 0x558 &&
                                                offsetof(Character, hand) == 0x55c
                                            ? 1
                                            : -1];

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
