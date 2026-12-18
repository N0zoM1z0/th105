#include "characters/CharacterEx.hpp"

namespace th105 {

int Character::configure_render_history(
    int countdown,
    signed char period,
    int color_mask)
{
    render_countdown = countdown;
    phase_674.set_period(period);
    return phase_674.set_color_mask(color_mask);
}

} // namespace th105
