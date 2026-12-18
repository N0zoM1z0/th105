#include "characters/RosterFighters.hpp"
#include "characters/CharacterObjectManager.hpp"
#ifndef TH105_CHARACTER_EX_LIFETIME_ELSEWHERE
#include "characters/CharacterExLifetime.cpp"
#endif

Youmu::Youmu(const th105::MatchSetup::Side *setup)
    : CharacterEx(setup)
{
    object_manager = new CharacterObjectManager<Youmu, YoumuObject>(this);
}
