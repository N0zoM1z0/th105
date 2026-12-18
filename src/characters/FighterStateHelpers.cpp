#include "../battle/collision/Collision.hpp"

namespace th105 {

struct FighterRosterOwner {
    virtual void unknown_00();
    virtual void unknown_04();
    virtual void unknown_08();
    virtual void unknown_0c();
    virtual void unknown_10();
    virtual void unknown_14();
    virtual void unknown_18();
    virtual void unknown_1c();
    virtual void bind_fighters(Character *previous, Character *current);
};

void Character::reset_for_roster(Character *other)
{
    if (attack_state.opponent) {
        reinterpret_cast<FighterRosterOwner *>(object_manager)
            ->bind_fighters(attack_state.opponent, other);
    }
    attack_state.opponent = other;
}

void Character::copy_action_word_176_to_174()
{
    attack_state.health = attack_state.max_health;
}

} // namespace th105
