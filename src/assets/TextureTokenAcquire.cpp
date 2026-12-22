#include "assets/TextureTokenManager.hpp"

namespace th105 {

void **TextureTokenManager::acquire(ResourceHandleToken &token)
{
    ScopedTextureTokenLock scope(&lock);
    unsigned slot;
    if (free_slots.empty()) {
        slot = cells.size();
        if (++last_generation > 0xffff)
            last_generation = 1;
        token.slot = static_cast<unsigned short>(slot);
        token.generation = static_cast<unsigned short>(last_generation);
        void *cell = 0;
        cells.push_back(cell);
        slots.push_back(&cells.back());
        generations.push_back(token.generation);
    } else {
        slot = free_slots.back();
        if (++last_generation > 0xffff)
            last_generation = 1;
        token.slot = static_cast<unsigned short>(slot);
        token.generation = static_cast<unsigned short>(last_generation);
        free_slots.pop_back();
        const unsigned generation = token.generation;
        generations[slot] = generation;
    }
    return slots.at(slot);
}

} // namespace th105
