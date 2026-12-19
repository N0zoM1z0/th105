#include "Collision.hpp"

using namespace th105;

int AttackObject::calculate_descriptor_scaled_quantity_1c()
{
    return static_cast<int>(
        calculate_base_hit_quantity() *
        static_cast<float>(attack_state.prepared_frame->quantity_1c));
}

int AttackObject::calculate_descriptor_scaled_quantity_20()
{
    return static_cast<int>(
        calculate_base_hit_quantity() *
        static_cast<float>(attack_state.prepared_frame->quantity_20));
}


// Native 0x45C090 is the PAT record vector provider, not a game method.
template std::vector<th105::PatRecord88>::size_type std::vector<th105::PatRecord88>::size() const;
