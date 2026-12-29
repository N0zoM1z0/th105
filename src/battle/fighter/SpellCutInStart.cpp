#include "SpellCutIn.hpp"

namespace th105 {

void SpellCutIn::start()
{
    state = 0;
    x = -640.0f;
    timer = 0;
    alpha = 0x80;
    sprite.set_color(0x80ffffff);
}

} // namespace th105
