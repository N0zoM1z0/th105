#include "characters/RosterFighters.hpp"
#include "characters/CharacterObjectManager.hpp"

Alice::Alice(const th105::MatchSetup::Side *setup)
    : CharacterEx(setup)
{
    battle_y_offset = -6.0f;
    object_manager = new CharacterObjectManager<Alice, AliceObject>(this);
}
