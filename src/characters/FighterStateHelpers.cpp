#include "Character.hpp"
#include "CharacterObjectManager.hpp"

namespace th105 {

void Character::set_opponent(Character *opponent)
{
    if (attack_state.opponent) {
        object_manager->replace_opponent_each(attack_state.opponent, opponent);
    }
    attack_state.opponent = opponent;
}

void Character::copy_action_word_176_to_174()
{
    attack_state.health = attack_state.max_health;
}

} // namespace th105
