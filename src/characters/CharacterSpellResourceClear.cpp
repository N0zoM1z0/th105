#include "characters/CharacterSpellResource.hpp"

#include <stddef.h>

namespace th105 {

// The common cleanup operates on the handle deque and spell tree at the
// front of both receiver views. It does not destroy either container.
typedef char CharacterSpellClearHandles[
    offsetof(CharacterSpellResources, core) +
        offsetof(ProfileDeckResourceGroupNative20, handles_00) ==
        offsetof(SpellDataOwner, image_handles_00) ? 1 : -1];
typedef char CharacterSpellClearTree[
    offsetof(CharacterSpellResources, core) +
        offsetof(ProfileDeckResourceGroupNative20, tree_14) ==
        offsetof(SpellDataOwner, local_tree_14) ? 1 : -1];

void CharacterSpellResources::clear_resources()
{
    reinterpret_cast<SpellDataOwner *>(this)->clear_spell_entries();
}

} // namespace th105
