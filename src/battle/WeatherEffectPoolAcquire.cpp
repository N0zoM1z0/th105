#include "characters/TObjectManagerBase.hpp"
#include "battle/EffectObjectHierarchy.hpp"
#include "battle/EffectSprite.cpp"
#include "battle/FighterActionScratch.cpp"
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
    if (free_slots_24.empty()) {
        slot = slots_04.size();
        if (++generation_counter_30 > 0xffff) generation_counter_30 = 1;
        memcpy(handle_bytes, &slot, sizeof(unsigned short));
        memcpy(handle_bytes + 2, &generation_counter_30, sizeof(unsigned short));
        WeatherEffectObject *object = new WeatherEffectObject;
        slots_04.push_back(object);
        generations_14.push_back(*handle_token >> 16);
    } else {
        slot = free_slots_24.back();
        if (++generation_counter_30 > 0xffff) generation_counter_30 = 1;
        memcpy(handle_bytes, &slot, sizeof(unsigned short));
        memcpy(handle_bytes + 2, &generation_counter_30, sizeof(unsigned short));
        free_slots_24.erase(--free_slots_24.end());
        unsigned generation = *handle_token >> 16;
        generations_14[slot] = generation;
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
    if (free_slots_24.empty()) {
        slot = slots_04.size();
        if (++generation_counter_30 > 0xffff) generation_counter_30 = 1;
        memcpy(handle_bytes, &slot, sizeof(unsigned short));
        memcpy(handle_bytes + 2, &generation_counter_30, sizeof(unsigned short));
        EffectObject *object = new EffectObject;
        slots_04.push_back(object);
        generations_14.push_back(*handle_token >> 16);
    } else {
        slot = free_slots_24.back();
        if (++generation_counter_30 > 0xffff) generation_counter_30 = 1;
        memcpy(handle_bytes, &slot, sizeof(unsigned short));
        memcpy(handle_bytes + 2, &generation_counter_30, sizeof(unsigned short));
        free_slots_24.erase(--free_slots_24.end());
        unsigned generation = *handle_token >> 16;
        generations_14[slot] = generation;
        new (slots_04.at(slot)) EffectObject;
    }
    return slots_04.at(slot);
}
