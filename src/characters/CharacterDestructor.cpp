#include "battle/fighter/CharacterWaveHandle.hpp"
#include "battle/spell/SpellData.hpp"
#include "battle/animation/AttackObjectLifetime.cpp"
#include "battle/animation/PatResourceContracts.hpp"
#include "ui/scene/Title.hpp"
#include "Character.hpp"
#include "CharacterObjectManager.hpp"
#include "audio/WaveService.hpp"

namespace th105 {

Character::~Character()
{
    for (unsigned i = 0; i < texture_handles->size(); ++i)
        g_title_resource_manager.release_title_resource_handle(texture_handles->at(i));
    texture_handles->clear();
    for (unsigned i = 0; i < textures_68c.size(); ++i)
        g_title_resource_manager.release_title_resource_handle(textures_68c.at(i));
    textures_68c.clear();
    g_title_resource_manager.release_title_resource_handle(face_texture.value);
    AttackObjectState *state = &attack_state;
    for (unsigned i = 0; i < 64; ++i)
        g_wave_service_lifetime.release_handle(state->wave_handles[i].value);
    delete[] state->wave_handles;
    delete object_manager;
    delete texture_handles;
    delete state->action_tree;
}

} // namespace th105
