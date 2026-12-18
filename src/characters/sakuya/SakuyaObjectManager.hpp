#pragma once

#include "battle/collision/Collision.hpp"
#include "characters/RosterObjectPools.hpp"

#include <stddef.h>

class Sakuya;

namespace th105 {

typedef ::SakuyaObject SakuyaObject;

struct SakuyaObjectPool {
    SakuyaObjectPoolStorage storage_00;

    SakuyaObject *acquire(unsigned *handle_token);
};

struct SakuyaObjectManagerBase {
    void *manager_vtable;
    SakuyaObjectPool pool_04;
    CollisionList linked_objects;

    SakuyaObject *acquire_and_link_object();
    void preallocate_object_pool(unsigned target_count);
    CollisionListNode *release_all_tracked_objects();
};

struct SakuyaObjectManager {
    void *interface_vtable;
    SakuyaObjectManagerBase base_04;
    ::Sakuya *owner_64;

    SakuyaObjectManager(::Sakuya *owner);
    SakuyaObject *spawn_object(
        SakuyaObject *parent,
        SakuyaObject *related,
        int action_id,
        float x,
        float y,
        signed char facing,
        unsigned char draw_layer,
        const unsigned *copied_words,
        int copied_word_count);
};

typedef char CheckSakuyaObjectManagerSize[
    sizeof(SakuyaObjectManager) == 0x68 ? 1 : -1];
typedef char CheckSakuyaObjectManagerOwnerOffset[
    offsetof(SakuyaObjectManager, owner_64) == 0x64 ? 1 : -1];
typedef char CheckSakuyaObjectObservedSize[
    sizeof(SakuyaObject) == 0x388 ? 1 : -1];
typedef char CheckSakuyaObjectHandleTokenOffset[
    offsetof(SakuyaObject, pool_handle) == 0x334 ? 1 : -1];
typedef char CheckSakuyaObjectCopiedWordsOffset[
    offsetof(SakuyaObject, spawn_params) == 0x340 ? 1 : -1];
typedef char CheckSakuyaObjectChildRefsOffset[
    offsetof(SakuyaObject, child_objects) == 0x350 ? 1 : -1];
typedef char CheckSakuyaObjectManagerBaseSize[
    sizeof(SakuyaObjectManagerBase) == 0x60 ? 1 : -1];
typedef char CheckSakuyaObjectManagerBaseListOffset[
    offsetof(SakuyaObjectManagerBase, linked_objects) == 0x54 ? 1 : -1];

} // namespace th105
