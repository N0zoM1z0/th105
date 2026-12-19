#include "SpellCutIn.hpp"

namespace th105 {

float __cdecl lookup_orientation_sine(int angle);

void SpellCutIn::update()
{
    int previous = state;
    if (previous < 0)
        return;

    switch (previous) {
    case 0: {
        float position =
            (lookup_orientation_sine(3 * timer) - 1.0f) * 480.0f - 64.0f;
        x = position;
        if (side == 1)
            x = 640.0f - position;
        if (timer == 30)
            state = 1;
        break;
    }
    case 1:
        if (timer == 0)
            state = 2;
        break;
    case 2:
        if (alpha != 0)
            alpha -= 2;
        else
            state = -1;
        sprite.set_color(
            (static_cast<unsigned>(alpha) << 24) | 0x00ffffffu);
        break;
    }

    if (previous == state)
        ++timer;
    else
        timer = 0;
}

void SpellCutIn::render()
{
    if (state >= 0)
        sprite.render(x, 32.0f);
}

} // namespace th105
