#include "characters/CharacterObject.hpp"
#include "AnimationAuxiliarySprite.hpp"
#include "SecondaryAnimationRender.hpp"

// 0x00493820: draw the object if it belongs to the draw layer being drawn,
// with its auxiliary sprite and ribbon.
void CharacterObject::render_group_callback(signed char group)
{
    if (group != draw_layer)
        return;

    if (aux_sprite) {
        aux_sprite->render_auxiliary();
        if (secondary_renderer)
            secondary_renderer->render_secondary();
        AnimationObject::render_main();
        aux_sprite->finish_render_pass();
        return;
    }

    if (secondary_renderer)
        secondary_renderer->render_secondary();
    AnimationObject::render_main();
}
