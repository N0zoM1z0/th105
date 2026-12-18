#include "RosterFighters.hpp"
#include "CharacterObjectManager.hpp"
#ifndef TH105_CHARACTER_EX_LIFETIME_ELSEWHERE
#include "CharacterExLifetime.cpp"
#endif

Youmu::Youmu(const th105::MatchSetup::Side *setup)
    : CharacterEx(setup)
{
    object_manager = new CharacterObjectManager<Youmu, YoumuObject>(this);
}
