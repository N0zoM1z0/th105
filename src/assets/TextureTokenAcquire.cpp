#include "assets/TextureTokenManager.hpp"

namespace th105 {

void **TextureTokenManager::acquire(ResourceHandleToken &token)
{
    ScopedTextureTokenLock scope(&lock_48);
    unsigned slot;
    if (free_slots.empty()) {
        slot = cells.size();
        if (++generation_44 > 0xffff)
            generation_44 = 1;
        token.slot_00 = static_cast<unsigned short>(slot);
        token.generation_02 = static_cast<unsigned short>(generation_44);
        void *cell = 0;
        cells.push_back(cell);
        slots.push_back(&cells.back());
        generations.push_back(token.generation_02);
    } else {
        slot = free_slots.back();
        if (++generation_44 > 0xffff)
            generation_44 = 1;
        token.slot_00 = static_cast<unsigned short>(slot);
        token.generation_02 = static_cast<unsigned short>(generation_44);
        free_slots.pop_back();
        const unsigned generation = token.generation_02;
        generations[slot] = generation;
    }
    return slots.at(slot);
}

} // namespace th105
