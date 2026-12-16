#include "battle/GameMode.hpp"

namespace th105 {

class StandardRosterCtorPrefix {
public:
    StandardRosterCtorPrefix(const MatchSetup::Side *setup);
    virtual ~StandardRosterCtorPrefix();
protected:
    unsigned char unknown_004[0x134];
    float field_138;
    unsigned char unknown_13c[0x51c];
    void *owned_manager_658;
};

#define TH105_DECLARE_ROSTER_CTOR(Name)                                      \
class Name;                                                                  \
class Name##ObjectManager {                                                  \
public:                                                                      \
    Name##ObjectManager(Name *owner);                                        \
private:                                                                     \
    unsigned char storage_00[0x68];                                          \
};                                                                           \
class Name : public StandardRosterCtorPrefix {                                              \
public:                                                                      \
    Name(const MatchSetup::Side *setup);                                    \
};                                                                           \
Name::Name(const MatchSetup::Side *setup) : StandardRosterCtorPrefix(setup)                 \
{                                                                            \
    owned_manager_658 = new Name##ObjectManager(this);                       \
}

TH105_DECLARE_ROSTER_CTOR(Reimu)
TH105_DECLARE_ROSTER_CTOR(Marisa)
TH105_DECLARE_ROSTER_CTOR(Sakuya)
TH105_DECLARE_ROSTER_CTOR(Patchouli)
TH105_DECLARE_ROSTER_CTOR(Remilia)
TH105_DECLARE_ROSTER_CTOR(Yuyuko)
TH105_DECLARE_ROSTER_CTOR(Yukari)
TH105_DECLARE_ROSTER_CTOR(Suika)
TH105_DECLARE_ROSTER_CTOR(Udonge)
TH105_DECLARE_ROSTER_CTOR(Komachi)
TH105_DECLARE_ROSTER_CTOR(Aya)
TH105_DECLARE_ROSTER_CTOR(Tenshi)

class Iku;
class IkuObjectManager {
public:
    IkuObjectManager(Iku *owner);
private:
    unsigned char storage_00[0x68];
};
class Iku : public StandardRosterCtorPrefix {
public:
    Iku(const MatchSetup::Side *setup);
};
Iku::Iku(const MatchSetup::Side *setup) : StandardRosterCtorPrefix(setup)
{
    field_138 = -6.0f;
    owned_manager_658 = new IkuObjectManager(this);
}

#undef TH105_DECLARE_ROSTER_CTOR

} // namespace th105
