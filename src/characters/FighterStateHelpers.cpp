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

void Character::restore_health_to_max()
{
    attack_state.health = attack_state.max_health;
}

} // namespace th105
