#include "characters/Character.hpp"
#include "ui/scene/Title.hpp"

namespace th105 {

CharacterSpriteResource98::~CharacterSpriteResource98()
{
    if (handle != 0) {
        g_title_resource_manager.release_title_resource_handle(handle);
        handle = 0;
    }
}

} // namespace th105
