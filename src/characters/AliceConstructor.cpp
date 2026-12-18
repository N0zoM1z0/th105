#include "RosterFighters.hpp"
#include "CharacterObjectManager.hpp"

Alice::Alice(const th105::MatchSetup::Side *setup)
    : CharacterEx(setup)
{
    battle_y_offset = -6.0f;
    object_manager = new CharacterObjectManager<Alice, AliceObject>(this);
}
