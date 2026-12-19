#define TH105_TOBJECT_MANAGER_BASE_DECLARATIONS_ONLY
#include "CharacterObjectManager.hpp"
#undef TH105_TOBJECT_MANAGER_BASE_DECLARATIONS_ONLY

#include "CharacterObjectManagerRuntime.hpp"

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
CharacterObjectManager<FighterType, ObjectType>::CharacterObjectManager(
    FighterType *owner)
    : TObjectManagerBase<ObjectType, CharacterObject>(), owner_64(owner)
{
    this->preallocate_object_pool(256);
}

// The shared implementations use the two base subobjects at +0 and +4
// and the owner at +0x64, independent of the roster-object specialization.
template <typename FighterType, typename ObjectType>
void CharacterObjectManager<FighterType, ObjectType>::release_all()
{
    this->release_all_tracked_objects();
}

template <typename FighterType, typename ObjectType>
void CharacterObjectManager<FighterType, ObjectType>::invoke_slot_40_each()
{
    reinterpret_cast<th105::CharacterObjectManagerRuntime *>(this)
        ->th105::CharacterObjectManagerRuntime::invoke_slot_40_each();
}

template <typename FighterType, typename ObjectType>
void CharacterObjectManager<FighterType, ObjectType>::update_objects()
{
    reinterpret_cast<th105::CharacterObjectManagerRuntime *>(this)
        ->th105::CharacterObjectManagerRuntime::update_objects();
}

template <typename FighterType, typename ObjectType>
void CharacterObjectManager<FighterType, ObjectType>::render_group_each(signed char group)
{
    reinterpret_cast<th105::CharacterObjectManagerRuntime *>(this)
        ->th105::CharacterObjectManagerRuntime::render_group_each(group);
}

template <typename FighterType, typename ObjectType>
void CharacterObjectManager<FighterType, ObjectType>::invoke_slot_30_each()
{
    reinterpret_cast<th105::CharacterObjectManagerRuntime *>(this)
        ->th105::CharacterObjectManagerRuntime::invoke_slot_30_each();
}

template <typename FighterType, typename ObjectType>
void CharacterObjectManager<FighterType, ObjectType>::render_each()
{
    reinterpret_cast<th105::CharacterObjectManagerRuntime *>(this)
        ->th105::CharacterObjectManagerRuntime::render_each();
}

template <typename FighterType, typename ObjectType>
void CharacterObjectManager<FighterType, ObjectType>::replace_parent_each(
    CharacterObject *old_parent, CharacterObject *new_parent)
{
    reinterpret_cast<th105::CharacterObjectManagerRuntime *>(this)
        ->th105::CharacterObjectManagerRuntime::replace_parent_each(
            reinterpret_cast<th105::CharacterManagerObjectRuntimeView *>(old_parent),
            reinterpret_cast<th105::CharacterManagerObjectRuntimeView *>(new_parent));
}

template <typename FighterType, typename ObjectType>
std::list<CharacterObject *> &CharacterObjectManager<FighterType, ObjectType>::objects()
{
    return this->linked_objects;
}

typedef char CharacterObjectManagerAlice_size_must_be_0x68[
    sizeof(CharacterObjectManager<Alice, AliceObject>) == 0x68 ? 1 : -1];

#define TH105_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR(FighterName) \
    template CharacterObjectManager<FighterName, FighterName##Object>:: \
        CharacterObjectManager(FighterName *owner)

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

#undef TH105_INSTANTIATE_CHARACTER_OBJECT_MANAGER_CTOR
