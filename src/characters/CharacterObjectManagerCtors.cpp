#define TH105_TOBJECT_MANAGER_BASE_DECLARATIONS_ONLY
#include "CharacterObjectManager.hpp"
#include "characters/tomori/Tomori.hpp"
#include "characters/tomori/TomoriObject.hpp"
#undef TH105_TOBJECT_MANAGER_BASE_DECLARATIONS_ONLY

class Reimu;
class Marisa;
class Sakuya;
class Alice;
class Patchouli;
class Youmu;
class Remilia;
class Yuyuko;
class Yukari;
class Suika;
class Udonge;
class Komachi;
class Aya;
class Iku;
class Tenshi;

template <typename FighterType, typename ObjectType>
CharacterObjectManager<FighterType, ObjectType>::CharacterObjectManager(FighterType *owner)
    : TObjectManagerBase<ObjectType, CharacterObject>(), owner_fighter(owner)
{
    this->preallocate_object_pool(256);
}

typedef CharacterObjectManager<Alice, AliceObject> AliceObjectManagerLayout;
typedef char
    AliceObjectManagerLayout_check[sizeof(AliceObjectManagerLayout) == 0x68 &&
                                           offsetof(AliceObjectManagerLayout, owner_fighter) == 0x64
                                       ? 1
                                       : -1];

#define TH105_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(FighterName)                           \
    template CharacterObjectManager<FighterName, FighterName##Object>::CharacterObjectManager( \
        FighterName *owner)

TH105_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Reimu);
TH105_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Marisa);
TH105_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Sakuya);
TH105_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Alice);
TH105_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Patchouli);
TH105_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Youmu);
TH105_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Remilia);
TH105_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Yuyuko);
TH105_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Yukari);
TH105_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Suika);
TH105_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Udonge);
TH105_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Komachi);
TH105_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Aya);
TH105_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Iku);
TH105_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Tenshi);
TH105_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(Tomori);

#undef TH105_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR
