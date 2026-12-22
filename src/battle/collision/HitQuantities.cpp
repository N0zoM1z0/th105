#include "Collision.hpp"

using namespace th105;

int AttackObject::calculate_scaled_hit_damage()
{
    return static_cast<int>(
        calculate_prepared_damage_scale() *
        static_cast<float>(attack_state.prepared_frame->base_hit_damage));
}

int AttackObject::calculate_scaled_chip_damage()
{
    return static_cast<int>(
        calculate_prepared_damage_scale() *
        static_cast<float>(attack_state.prepared_frame->base_chip_damage));
}


// Native 0x45C090 is the PAT record vector provider, not a game method.
template std::vector<th105::CharacterFrameData>::size_type std::vector<th105::CharacterFrameData>::size() const;
