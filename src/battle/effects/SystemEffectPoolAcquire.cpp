#include "battle/effects/SystemEffectManager.hpp"
#include <new>

namespace {

class PoolLockGuard {
public:
    PoolLockGuard(th105::CriticalSectionWrapper *lock)
        : lock_(lock)
    {
        lock_->enter();
    }

    ~PoolLockGuard()
    {
        lock_->leave();
    }

private:
    th105::CriticalSectionWrapper *lock_;
};

struct SystemEffectHandle {
    unsigned short slot;
    unsigned short generation;
};

} // namespace

template <>
SystemEffectObject *CHandleManagerEx<SystemEffectObject>::acquire(unsigned *handle_token)
{
    PoolLockGuard guard(&lock_34);
    SystemEffectHandle *handle = reinterpret_cast<SystemEffectHandle *>(handle_token);
    unsigned slot;

    if (free_slots.empty()) {
        slot = slots_04.size();
        if (++generation_counter > 0xffff)
            generation_counter = 1;
        handle->slot = static_cast<unsigned short>(slot);
        handle->generation = static_cast<unsigned short>(generation_counter);

        SystemEffectObject *object = new SystemEffectObject;
        slots_04.push_back(object);
        generations.push_back(handle->generation);
    } else {
        slot = free_slots.back();
        if (++generation_counter > 0xffff)
            generation_counter = 1;
        handle->slot = static_cast<unsigned short>(slot);
        handle->generation = static_cast<unsigned short>(generation_counter);

        free_slots.erase(--free_slots.end());
        unsigned generation = handle->generation;
        generations[slot] = generation;
        new (slots_04.at(slot)) SystemEffectObject;
    }

    return slots_04.at(slot);
}
