#include "battle/animation/AttackObject.hpp"
#include "battle/animation/AnimationAuxiliarySprite.hpp"

void AttackObject::publish_bounds_descriptor(
    int x1, int y1, int x2, int y2,
    short metadata_10, short metadata_12, short metadata_14)
{
    if (!attack_state.bounds)
        attack_state.bounds = new th105::AttackBounds;

    if (x1 > x2) {
        attack_state.bounds->min_x = x2;
        attack_state.bounds->max_x = x1;
    } else {
        attack_state.bounds->min_x = x1;
        attack_state.bounds->max_x = x2;
    }

    if (y1 > y2) {
        attack_state.bounds->min_y = y2;
        attack_state.bounds->max_y = y1;
    } else {
        attack_state.bounds->min_y = y1;
        attack_state.bounds->max_y = y2;
    }

    attack_state.bounds->metadata_10 = metadata_10;
    attack_state.bounds->metadata_12 = metadata_12;
    attack_state.bounds->metadata_14 = metadata_14;
}

void AnimationObject::release_auxiliary_renderer()
{
    if (aux_sprite) {
        delete aux_sprite;
        aux_sprite = 0;
    }
}
