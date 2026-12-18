#include "characters/TObjectManagerBase.hpp"
#include "battle/effects/EffectObjectHierarchy.hpp"
#include "battle/animation/EffectSprite.cpp"
#include "battle/fighter/FighterActionScratch.cpp"
#include <new>
#include <string.h>

namespace {
class PoolLockGuard {
public:
    PoolLockGuard(th105::CriticalSectionWrapper *lock): lock_(lock) { lock_->enter(); }
    ~PoolLockGuard() { lock_->leave(); }
private: th105::CriticalSectionWrapper *lock_;
};
}


// Native x86 tokens store the slot in the low word and generation in the high
// word. Byte copies preserve those writes without aliasing the unsigned token.
template <>
WeatherEffectObject *CHandleManagerEx<WeatherEffectObject>::acquire(unsigned *handle_token)
{
    PoolLockGuard guard(&lock_34);
    unsigned char *handle_bytes = reinterpret_cast<unsigned char *>(handle_token);
    unsigned slot;
    if (free_slots.empty()) {
        slot = slots_04.size();
        if (++generation_counter > 0xffff) generation_counter = 1;
        memcpy(handle_bytes, &slot, sizeof(unsigned short));
        memcpy(handle_bytes + 2, &generation_counter, sizeof(unsigned short));
        WeatherEffectObject *object = new WeatherEffectObject;
        slots_04.push_back(object);
        generations.push_back(*handle_token >> 16);
    } else {
        slot = free_slots.back();
        if (++generation_counter > 0xffff) generation_counter = 1;
        memcpy(handle_bytes, &slot, sizeof(unsigned short));
        memcpy(handle_bytes + 2, &generation_counter, sizeof(unsigned short));
        free_slots.erase(--free_slots.end());
        unsigned generation = *handle_token >> 16;
        generations[slot] = generation;
        new (slots_04.at(slot)) WeatherEffectObject;
    }
    return slots_04.at(slot);
}
template <>
EffectObject *CHandleManagerEx<EffectObject>::acquire(unsigned *handle_token)
{
    PoolLockGuard guard(&lock_34);
    unsigned char *handle_bytes = reinterpret_cast<unsigned char *>(handle_token);
    unsigned slot;
    if (free_slots.empty()) {
        slot = slots_04.size();
        if (++generation_counter > 0xffff) generation_counter = 1;
        memcpy(handle_bytes, &slot, sizeof(unsigned short));
        memcpy(handle_bytes + 2, &generation_counter, sizeof(unsigned short));
        EffectObject *object = new EffectObject;
        slots_04.push_back(object);
        generations.push_back(*handle_token >> 16);
    } else {
        slot = free_slots.back();
        if (++generation_counter > 0xffff) generation_counter = 1;
        memcpy(handle_bytes, &slot, sizeof(unsigned short));
        memcpy(handle_bytes + 2, &generation_counter, sizeof(unsigned short));
        free_slots.erase(--free_slots.end());
        unsigned generation = *handle_token >> 16;
        generations[slot] = generation;
        new (slots_04.at(slot)) EffectObject;
    }
    return slots_04.at(slot);
}
