#include "AnimationAuxiliarySprite.hpp"
#include "AttackObject.hpp"
#include "characters/AnimationSequenceVirtuals.hpp"
#include "SpriteTextureSetup.hpp"

#include <map>

namespace th105 {

} // namespace th105

using namespace th105;

void AttackObject::replace_auxiliary_sprite(short resource_id)
{
    if (aux_sprite)
        delete aux_sprite;
    aux_sprite = new AuxiliarySpriteRuntimeView;

    // The checked iterator remains alive through the frame access. Splitting
    // off a sequence pointer changes its lifetime and the target stack reuse.
    PatRecord88 &frame =
        reinterpret_cast<AnimationSequenceMap *>(attack_state.action_tree)->find(resource_id)->second->records[0];
    int const height = static_cast<short>(frame.texture_height_bits);
    int const width = static_cast<short>(frame.texture_width_bits);
    int const y = static_cast<short>(frame.texture_y_bits);
    int const x = static_cast<short>(frame.texture_x_bits);
    unsigned const texture = texture_handles->at(static_cast<short>(frame.texture_index_bits));
    aux_sprite->sprite.set_texture_options(
            texture, x, y, width, height, 0, 0);
    aux_sprite->pivot_x = static_cast<short>(frame.pivot_x_bits);
    aux_sprite->pivot_y = static_cast<short>(frame.pivot_y_bits);
    aux_sprite->scale_y = 1.0f;
    aux_sprite->scale_x = 1.0f;
    aux_sprite->rotation = 0.0f;
}
