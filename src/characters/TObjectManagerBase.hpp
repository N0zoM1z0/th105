#pragma once

#include <list>
#include "engine/CCriticalSection.hpp"

#include <list>
#include <stddef.h>
#include <vector>

class SakuyaObject;
class CharacterObject;
namespace th105 {
class Character;
}
class ReimuObject;
class MarisaObject;
class AliceObject;
class PatchouliObject;
class YoumuObject;
class RemiliaObject;
class YuyukoObject;
class YukariObject;
class SuikaObject;
class UdongeObject;
class KomachiObject;
class AyaObject;
class IkuObject;
class TenshiObject;

template <typename ObjectType> class CHandleManagerEx {
public:
    CHandleManagerEx();
    virtual ~CHandleManagerEx();
    ObjectType *acquire(unsigned *handle_token);
    void release_handle(unsigned handle_token);

    std::vector<ObjectType *> slots;
    std::vector<unsigned> generations;
    std::list<unsigned> free_slots;
    unsigned generation_counter;
    th105::CCriticalSection lock;
};

class AnimationObject;

template <typename ObjectType, typename BaseObjectType> class TObjectManagerBase {
public:
    TObjectManagerBase();
    virtual ~TObjectManagerBase();
    ObjectType *acquire_and_link_object();
    void preallocate_object_pool(unsigned target_count);
    void release_all_tracked_objects();
    void update_and_prune(void (BaseObjectType::*method)());
    void invoke_each(void (BaseObjectType::*method)(signed char), signed char value);
    void invoke_each(void (BaseObjectType::*method)(::AnimationObject *), ::AnimationObject *value);
    void invoke_each(void (BaseObjectType::*method)());
    void invoke_each(void (BaseObjectType::*method)(th105::Character *, th105::Character *),
                     th105::Character *first, th105::Character *second);

    CHandleManagerEx<ObjectType> handle_pool;
    std::list<BaseObjectType *> linked_objects;
};

#ifndef TH105_TOBJECT_MANAGER_BASE_DECLARATIONS_ONLY
template <typename ObjectType, typename BaseObjectType>
TObjectManagerBase<ObjectType, BaseObjectType>::TObjectManagerBase()
    : handle_pool(), linked_objects()
{
}

template <typename ObjectType, typename BaseObjectType>
TObjectManagerBase<ObjectType, BaseObjectType>::~TObjectManagerBase()
{
    release_all_tracked_objects();
}
#endif

typedef char SakuyaCHandleManagerEx_size_must_be_0x50[sizeof(CHandleManagerEx<SakuyaObject>) == 0x50
                                                          ? 1
                                                          : -1];
typedef TObjectManagerBase<SakuyaObject, CharacterObject> SakuyaTObjectManagerBase;
typedef char
    SakuyaTObjectManagerBase_size_must_be_0x60[sizeof(SakuyaTObjectManagerBase) == 0x60 ? 1 : -1];
typedef char SakuyaTObjectManagerBase_pool_offset_must_be_0x04
    [offsetof(SakuyaTObjectManagerBase, handle_pool) == 0x04 ? 1 : -1];
typedef char SakuyaTObjectManagerBase_list_offset_must_be_0x54
    [offsetof(SakuyaTObjectManagerBase, linked_objects) == 0x54 ? 1 : -1];
