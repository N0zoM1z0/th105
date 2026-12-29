#include <stddef.h>
#include "characters/RosterFighters.hpp"

using namespace th105;

// Shared tail of the Udonge action initialization. The three fields are typed
// so one assigned value is carried across all three stores.
int Udonge::reset_action_visual_state()
{
    opacity_scale = 1.0f;
    return color_alpha = opacity = 255;
}
