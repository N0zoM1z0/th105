#include "battle/animation/AttackObject.hpp"
#include "battle/animation/AnimationAuxiliarySprite.hpp"

void AttackObject::publish_bounds_descriptor(int x1, int y1, int x2, int y2, short angle,
                                             short pivot_x, short pivot_y)
{
    if (!attack_state.bounds)
        attack_state.bounds = new th105::AttackBounds;

    if (x1 > x2) {
        attack_state.bounds->box.left = x2;
        attack_state.bounds->box.right = x1;
    } else {
        attack_state.bounds->box.left = x1;
        attack_state.bounds->box.right = x2;
    }

    if (y1 > y2) {
        attack_state.bounds->box.top = y2;
        attack_state.bounds->box.bottom = y1;
    } else {
        attack_state.bounds->box.top = y1;
        attack_state.bounds->box.bottom = y2;
    }

    attack_state.bounds->angle = angle;
    attack_state.bounds->pivot_x = pivot_x;
    attack_state.bounds->pivot_y = pivot_y;
}

void AnimationObject::release_auxiliary_renderer()
{
    if (aux_sprite) {
        delete aux_sprite;
        aux_sprite = 0;
    }
}
