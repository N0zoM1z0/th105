#include "AnimationAuxiliarySprite.hpp"
#include "AttackObject.hpp"
#include "characters/AnimationSequenceVirtuals.hpp"
#include "battle/animation/EffectSprite.hpp"

#include <map>

using namespace th105;

void AttackObject::replace_auxiliary_sprite(short resource_id)
{
    if (aux_sprite)
        delete aux_sprite;
    aux_sprite = new AuxiliarySprite;

    // The checked iterator lives through the frame access.
    CharacterFrameData &frame =
        attack_state.action_tree->find(resource_id)->second->records[0];
    int const height = static_cast<short>(frame.texture_height_bits);
    int const width = static_cast<short>(frame.texture_width_bits);
    int const y = static_cast<short>(frame.texture_y_bits);
    int const x = static_cast<short>(frame.texture_x_bits);
    DesignTextureHandle const texture = texture_handles->at(static_cast<short>(frame.texture_index_bits));
    aux_sprite->sprite.set_texture_options(
            texture, x, y, width, height, 0, 0);
    aux_sprite->pivot_x = static_cast<short>(frame.pivot_x_bits);
    aux_sprite->pivot_y = static_cast<short>(frame.pivot_y_bits);
    aux_sprite->scale_y = 1.0f;
    aux_sprite->scale_x = 1.0f;
    aux_sprite->rotation = 0.0f;
}
