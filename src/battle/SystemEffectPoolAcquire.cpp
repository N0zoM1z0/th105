#include "battle/SystemEffectManager.hpp"
#include <new>
#include <string.h>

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

} // namespace


template <>
SystemEffectObject *CHandleManagerEx<SystemEffectObject>::acquire(unsigned *handle_token)
{
    PoolLockGuard guard(&lock_34);
    // The native token is written as two x86 words, low slot then generation.
    unsigned char *handle_bytes = reinterpret_cast<unsigned char *>(handle_token);
    unsigned slot;

    if (free_slots_24.empty()) {
        slot = slots_04.size();
        if (++generation_counter_30 > 0xffff)
            generation_counter_30 = 1;
        memcpy(handle_bytes, &slot, sizeof(unsigned short));
        memcpy(handle_bytes + 2, &generation_counter_30, sizeof(unsigned short));

        SystemEffectObject *object = new SystemEffectObject;
        slots_04.push_back(object);
        generations_14.push_back(*handle_token >> 16);
    } else {
        const unsigned &recycled_slot = free_slots_24.back();
        if (++generation_counter_30 > 0xffff)
            generation_counter_30 = 1;
        slot = recycled_slot;
        memcpy(handle_bytes, &slot, sizeof(unsigned short));
        memcpy(handle_bytes + 2, &generation_counter_30, sizeof(unsigned short));

        free_slots_24.erase(--free_slots_24.end());
        unsigned generation = *handle_token >> 16;
        generations_14[slot] = generation;
        new (slots_04.at(slot)) SystemEffectObject;
    }

    return slots_04.at(slot);
}
