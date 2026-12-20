#include "characters/CharacterEx.hpp"

namespace th105 {

int Character::configure_render_history(
    int countdown,
    signed char period,
    int color_mask)
{
    render_countdown = countdown;
    render_history.set_period(period);
    return render_history.set_color_mask(color_mask);
}

} // namespace th105
