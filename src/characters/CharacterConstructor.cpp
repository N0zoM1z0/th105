#include "Character.hpp"
#include "battle/fighter/CharacterWaveHandle.hpp"

namespace th105 {

Character::Character(const MatchSetup::Side *setup)
    : face_texture(0)
{
    attack_state.related_object = this;
    attack_state.owner_fighter = this;

    attack_state.action_tree = new CharacterActionTree;
    texture_handles = new std::vector<DesignTextureHandle>;
    attack_state.wave_handles = new WaveHandle[64];

    input_binding = 0;

    character_key_330 = setup->character_key_00;
    option_335 = setup->fighter_option_05;
    player_index = setup->fighter_option_04;
    spell_deck.initialize_side_payload(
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
