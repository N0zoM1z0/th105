#include "battle/animation/SecondaryAnimationRender.hpp"
#include "characters/CharacterObject.hpp"
#include "AnimationSequenceVirtuals.hpp"

#include <map>

using namespace th105;

void CharacterObject::replace_secondary_animation(short key, float half_width,
                                                  int sample_span_limit, int subdivisions_per_span,
                                                  int blend_mode)
{
    {
        if (secondary_renderer)
            delete secondary_renderer;
        secondary_renderer = new SecondaryAnimation;
    }

    // A temporary checked iterator.
    PatGroup *const block = attack_state.action_tree->find(key)->second;
    CharacterFrameData &frame = block->records[0];
    secondary_renderer->initialize(this, &frame, half_width, sample_span_limit,
                                   subdivisions_per_span, blend_mode);
}
