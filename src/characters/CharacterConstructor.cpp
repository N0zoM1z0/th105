#include "Character.hpp"
#include "battle/fighter/CharacterWaveHandle.hpp"

namespace th105 {

Character::Character(const MatchSetup::Side *setup)
    : texture_338(0)
{
    // AttackObject exposes these slots through several typed runtime views.
    attack_state.related_object = this;
    attack_state.owner_fighter = this;

    CharacterActionTree *tree = new CharacterActionTree;
    *reinterpret_cast<CharacterActionTree **>(reinterpret_cast<unsigned char *>(this) + 0x160) = tree;

    std::vector<DesignTextureHandle> *textures = new std::vector<DesignTextureHandle>;
    *reinterpret_cast<std::vector<DesignTextureHandle> **>(reinterpret_cast<unsigned char *>(this) + 0x130) = textures;

    CharacterWaveHandle4 *waves = new CharacterWaveHandle4[64];
    *reinterpret_cast<CharacterWaveHandle4 **>(reinterpret_cast<unsigned char *>(this) + 0x164) = waves;

    input_binding = 0;

    character_key_330 = setup->character_key_00;
    option_335 = setup->fighter_option_05;
    player_index = setup->fighter_option_04;
    spell_data_4f0.initialize_side_payload(
        reinterpret_cast<const ShortDeque8 *>(&setup->deck));
    input_binding = setup->transition_link;
    if (input_binding == 0)
        fighter_category = setup->fighter_category_06;
    else
        fighter_category = 0;
}

// The abstract Character table uses the empty slot at 0x0041F890.
// CharacterEx replaces it with the shared per-frame update.
void Character::update_shared_state()
{
}

} // namespace th105
