#include "RosterFighters.hpp"
#include "CharacterObjectManager.hpp"

Alice::Alice(const th105::MatchSetup::Side *setup)
    : CharacterEx(setup)
{
    battle_y_offset_138 = -6.0f;
    owned_manager_658 = new CharacterObjectManager<Alice, AliceObject>(this);
}
