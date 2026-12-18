#include "CharacterObjectEffects.hpp"
#include "characters/CharacterObject.hpp"
#include "AnimationSequenceVirtuals.hpp"

#include <map>

namespace th105 {

} // namespace th105

using namespace th105;

void CharacterObject::replace_secondary_animation(
    int key, float half_width, int subdivision_count,
    int band_count, int blend_mode)
{
    {
        if (secondary_renderer)
            delete secondary_renderer;
        secondary_renderer = new SecondaryAnimationRenderRuntimeView;
    }

    key = static_cast<short>(key);
    // A real temporary checked iterator lets VC8 reuse the completed new
    // expression's cleanup slot. An explicit out-parameter facade does not.
    AnimationSequenceBlock *const block =
        reinterpret_cast<AnimationSequenceMap *>(attack_state.action_tree)->find(key)->second;
    AnimationSequenceFrame &frame = block->records[0];
    secondary_renderer->initialize(
        reinterpret_cast<SecondaryAnimationOwnerRuntimeView *>(this),
        reinterpret_cast<const SecondaryAnimationFrameRuntimeView *>(&frame),
        half_width, subdivision_count, band_count, blend_mode);
}
