#include "Collision.hpp"

using namespace th105;

int AttackObject::calculate_scaled_hit_damage()
{
    return calculate_prepared_damage_scale() *
        attack_state.prepared_frame->base_hit_damage;
}

int AttackObject::calculate_scaled_chip_damage()
{
    return calculate_prepared_damage_scale() *
        attack_state.prepared_frame->base_chip_damage;
}


// 0x0045C090 is the vector of PAT records.
template std::vector<th105::CharacterFrameData>::size_type std::vector<th105::CharacterFrameData>::size() const;
