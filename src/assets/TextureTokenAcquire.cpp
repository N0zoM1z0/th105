#include "assets/TextureTokenManager.hpp"

namespace th105 {

void **TextureTokenManager::acquire(ResourceHandleToken &token)
{
    ScopedTextureTokenLock scope(&lock_48);
    unsigned slot;
    if (free_slots_38.empty()) {
        slot = cells_04.size();
        if (++generation_44 > 0xffff)
            generation_44 = 1;
        token.slot_00 = static_cast<unsigned short>(slot);
        token.generation_02 = static_cast<unsigned short>(generation_44);
        void *cell = 0;
        cells_04.push_back(cell);
        slots_18.push_back(&cells_04.back());
        generations_28.push_back(token.generation_02);
    } else {
        slot = free_slots_38.back();
        if (++generation_44 > 0xffff)
            generation_44 = 1;
        token.slot_00 = static_cast<unsigned short>(slot);
        token.generation_02 = static_cast<unsigned short>(generation_44);
        free_slots_38.pop_back();
        const unsigned generation = token.generation_02;
        generations_28[slot] = generation;
    }
    return slots_18.at(slot);
}

} // namespace th105
