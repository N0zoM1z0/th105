#include "characters/ObjectPoolHandle.hpp"
#include "characters/TObjectManagerBase.hpp"
#include "battle/effects/EffectObjectHierarchy.hpp"

#include <new>
#include "engine/ScopedLock.hpp"

void EffectObjectBase::update_action()
{
    reinterpret_cast<AnimationObject *>(this)->advance_frame_and_dispatch();
}

// The Select vtable uses the shared empty action-entry slot at 0x0041F890.
void CSelectObject::initialize_effect_action()
{
}

#define TH105_DEFINE_EFFECT_POOL_ACQUIRE(ObjectType)                                      \
    template <> ObjectType *CHandleManagerEx<ObjectType>::acquire(unsigned *handle_token) \
    {                                                                                     \
        th105::ScopedLock guard(&lock);                                                   \
        th105::ObjectPoolHandle *handle =                                                 \
            reinterpret_cast<th105::ObjectPoolHandle *>(handle_token);                    \
        unsigned slot;                                                                    \
                                                                                          \
        if (free_slots.empty()) {                                                         \
            slot = slots.size();                                                          \
            if (++generation_counter > 0xffff)                                            \
                generation_counter = 1;                                                   \
            handle->slot = slot;                                                          \
            handle->generation = generation_counter;                                      \
                                                                                          \
            ObjectType *object = new ObjectType;                                          \
            slots.push_back(object);                                                      \
            generations.push_back(handle->generation);                                    \
        } else {                                                                          \
            slot = free_slots.back();                                                     \
            if (++generation_counter > 0xffff)                                            \
                generation_counter = 1;                                                   \
            handle->slot = slot;                                                          \
            handle->generation = generation_counter;                                      \
                                                                                          \
            free_slots.erase(--free_slots.end());                                         \
            unsigned generation = handle->generation;                                     \
            generations[slot] = generation;                                               \
            new (slots.at(slot)) ObjectType;                                              \
        }                                                                                 \
                                                                                          \
        return slots.at(slot);                                                            \
    }

TH105_DEFINE_EFFECT_POOL_ACQUIRE(CSelectObject)
TH105_DEFINE_EFFECT_POOL_ACQUIRE(InfoEffectObject)

#undef TH105_DEFINE_EFFECT_POOL_ACQUIRE
