#include "battle/CharacterWaveHandle.hpp"
#include "CharacterSpellResource.hpp"
#include "battle/AttackObjectLifetime.cpp"
#include "battle/PatResourceContracts.hpp"
#include "ui/Title.hpp"
#include "Character.hpp"
#include "CharacterObjectManager.hpp"
#include "audio/WaveService.hpp"

namespace th105 {

struct CharacterBaseResourcesView {
    unsigned char prefix_000[0x130];
    std::vector<DesignTextureHandle> *textures_130;
    unsigned char gap_134[0x2c];
    CharacterActionTree *actions_160;
    CharacterWaveHandle4 *waves_164;
};

Character::~Character()
{
    CharacterBaseResourcesView *resources =
        reinterpret_cast<CharacterBaseResourcesView *>(this);
    for (unsigned i = 0; i < resources->textures_130->size(); ++i)
        g_title_resource_manager.release_title_resource_handle(resources->textures_130->at(i));
    resources->textures_130->clear();
    for (unsigned i = 0; i < textures_68c.size(); ++i)
        g_title_resource_manager.release_title_resource_handle(textures_68c.at(i));
    textures_68c.clear();
    g_title_resource_manager.release_title_resource_handle(texture_338);
    for (unsigned i = 0; i < 64; ++i)
        g_wave_service_lifetime.release_handle(resources->waves_164[i].value);
    delete[] resources->waves_164;
    delete owned_manager_658;
    delete resources->textures_130;
    delete resources->actions_160;
}

} // namespace th105
