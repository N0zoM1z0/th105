#include "RosterFighters.hpp"
#include "CharacterObjectManager.hpp"

#define TH105_DEFINE_ROSTER_CTOR(Name)                                         \
    Name::Name(const th105::MatchSetup::Side *setup) : CharacterEx(setup)       \
    {                                                                         \
        owned_manager_658 = new CharacterObjectManager<Name, Name##Object>(this); \
    }

TH105_DEFINE_ROSTER_CTOR(Reimu)
TH105_DEFINE_ROSTER_CTOR(Marisa)
TH105_DEFINE_ROSTER_CTOR(Sakuya)
TH105_DEFINE_ROSTER_CTOR(Patchouli)
TH105_DEFINE_ROSTER_CTOR(Remilia)
TH105_DEFINE_ROSTER_CTOR(Yuyuko)
TH105_DEFINE_ROSTER_CTOR(Yukari)
TH105_DEFINE_ROSTER_CTOR(Suika)
TH105_DEFINE_ROSTER_CTOR(Udonge)
TH105_DEFINE_ROSTER_CTOR(Komachi)
TH105_DEFINE_ROSTER_CTOR(Aya)
TH105_DEFINE_ROSTER_CTOR(Tenshi)

#undef TH105_DEFINE_ROSTER_CTOR

Iku::Iku(const th105::MatchSetup::Side *setup) : CharacterEx(setup)
{
    battle_y_offset_138 = -6.0f;
    owned_manager_658 = new CharacterObjectManager<Iku, IkuObject>(this);
}
