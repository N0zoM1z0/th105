#include "battle/effects/SystemEffectManager.hpp"
#include "characters/ObjectPoolHandle.hpp"
#include <new>
#include "engine/ScopedLock.hpp"

template <>
SystemEffectObject *CHandleManagerEx<SystemEffectObject>::acquire(unsigned *handle_token)
{
    th105::ScopedLock guard(&lock);
    th105::ObjectPoolHandle *handle =
        reinterpret_cast<th105::ObjectPoolHandle *>(handle_token);
    unsigned slot;

    if (free_slots.empty()) {
        slot = slots.size();
        if (++generation_counter > 0xffff)
            generation_counter = 1;
        handle->slot = slot;
        handle->generation = generation_counter;

        SystemEffectObject *object = new SystemEffectObject;
        slots.push_back(object);
        generations.push_back(handle->generation);
    } else {
        slot = free_slots.back();
        if (++generation_counter > 0xffff)
            generation_counter = 1;
        handle->slot = slot;
        handle->generation = generation_counter;

        free_slots.erase(--free_slots.end());
        unsigned generation = handle->generation;
        generations[slot] = generation;
        new (slots.at(slot)) SystemEffectObject;
    }

    return slots.at(slot);
}
