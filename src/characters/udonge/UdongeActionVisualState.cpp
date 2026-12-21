#include <stddef.h>
#include "characters/RosterFighters.hpp"

using namespace th105;

namespace th105 {

// Udonge action-entry callers use this tail helper after publishing their
// action-specific motion state.  Keep the three observed fields typed rather
// than treating the tail as an opaque blob: VC8 then preserves the assignment
// expression's EAX/AX/AL value across all three stores.

} // namespace th105

int Udonge::reset_action_visual_state()
{
    opacity_scale = 1.0f;
    return color_alpha = static_cast<unsigned char>(opacity = 255);
}
