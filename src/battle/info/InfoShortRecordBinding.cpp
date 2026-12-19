#include "InfoComboRuntime.hpp"

namespace th105 {

void ComboCounter::bind(ComboDisplay *combo, Character *owner)
{
    display = combo;
    fighter = owner;
    slide_in = 90;
    visible_frames = 0;
    shown_modifiers = 0;
}

} // namespace th105
