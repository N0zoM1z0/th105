#include "battle/fighter/CharacterWaveHandle.hpp"
#include "battle/spell/SpellData.hpp"
#include "battle/animation/AttackObjectLifetime.cpp"
#include "battle/animation/PatResourceContracts.hpp"
#include "ui/scene/Title.hpp"
#include "Character.hpp"
#include "CharacterObjectManager.hpp"
#include "audio/WaveService.hpp"

namespace th105 {

struct CharacterBaseResourcesView {
    unsigned char prefix_000[0x130];
    std::vector<DesignTextureHandle> *textures;
    unsigned char gap_134[0x2c];
    CharacterActionTree *actions;
    CharacterWaveHandle4 *waves;
};

Character::~Character()
{
    CharacterBaseResourcesView *resources =
        reinterpret_cast<CharacterBaseResourcesView *>(this);
    for (unsigned i = 0; i < resources->textures->size(); ++i)
        g_title_resource_manager.release_title_resource_handle(resources->textures->at(i));
    resources->textures->clear();
    for (unsigned i = 0; i < textures_68c.size(); ++i)
        g_title_resource_manager.release_title_resource_handle(textures_68c.at(i));
    textures_68c.clear();
    g_title_resource_manager.release_title_resource_handle(texture_338);
    for (unsigned i = 0; i < 64; ++i)
        g_wave_service_lifetime.release_handle(resources->waves[i].value);
    delete[] resources->waves;
    delete object_manager;
    delete resources->textures;
    delete resources->actions;
}

} // namespace th105
