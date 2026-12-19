#pragma once

#include "TObjectManagerBase.hpp"

#include <new>

namespace th105 {

struct ObjectPoolHandle {
    unsigned short slot;
    unsigned short generation;
};

class ObjectPoolLock {
public:
    __forceinline ObjectPoolLock(CriticalSectionWrapper *lock) : lock_(lock)
    {
        lock_->enter();
    }

    __forceinline ~ObjectPoolLock()
    {
        lock_->leave();
    }

private:
    CriticalSectionWrapper *lock_;
};

} // namespace th105

// Hand out a free slot (reconstructing the object in place) or grow the
// pool, and return the slot and a fresh generation through handle_token.
template <typename ObjectType>
ObjectType *CHandleManagerEx<ObjectType>::acquire(unsigned *handle_token)
{
    th105::ObjectPoolLock guard(&lock_34);
    th105::ObjectPoolHandle *handle =
        reinterpret_cast<th105::ObjectPoolHandle *>(handle_token);
    unsigned slot;

    if (free_slots.empty()) {
        slot = slots_04.size();
        if (++generation_counter > 0xffff) {
            generation_counter = 1;
        }
        handle->slot = static_cast<unsigned short>(slot);
        handle->generation = static_cast<unsigned short>(generation_counter);

        ObjectType *object = new ObjectType;
        slots_04.push_back(object);
        generations.push_back(handle->generation);
    } else {
        slot = free_slots.back();
        if (++generation_counter > 0xffff) {
            generation_counter = 1;
        }
        handle->slot = static_cast<unsigned short>(slot);
        handle->generation = static_cast<unsigned short>(generation_counter);

        free_slots.erase(--free_slots.end());
        unsigned generation = handle->generation;
        generations[slot] = generation;
        new (slots_04.at(slot)) ObjectType;
    }

    return slots_04.at(slot);
}
