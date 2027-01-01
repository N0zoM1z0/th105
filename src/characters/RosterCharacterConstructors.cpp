#include "RosterFighters.hpp"
#include "CharacterObjectManager.hpp"
#include "characters/tomori/Tomori.hpp"
#include "characters/tomori/TomoriObject.hpp"

#define TH105_DEFINE_ROSTER_CTOR(Name)                                         \
    Name::Name(const th105::MatchSetup::Side *setup) : CharacterEx(setup)      \
    {                                                                          \
        object_manager = new CharacterObjectManager<Name, Name##Object>(this); \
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
TH105_DEFINE_ROSTER_CTOR(Tomori)

#undef TH105_DEFINE_ROSTER_CTOR

Iku::Iku(const th105::MatchSetup::Side *setup) : CharacterEx(setup)
{
    stage_projection_y_offset = -6.0f;
    object_manager = new CharacterObjectManager<Iku, IkuObject>(this);
}
