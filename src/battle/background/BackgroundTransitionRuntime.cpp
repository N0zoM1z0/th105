#include "battle/background/BackgroundBase.hpp"

namespace th105 {

void BackgroundBase::set_transition(int state, float alpha_delta)
{
    fade_state = state;
    switch (state) {
    case FADE_IN:
        fade_alpha_delta = alpha_delta;
        break;
    case FADE_OPAQUE:
        fade_alpha = 1.0f;
        break;
    case FADE_OUT:
        fade_alpha_delta = alpha_delta;
        break;
    case FADE_TRANSPARENT:
        fade_alpha = 0.0f;
        break;
    }

    {
        unsigned i = 0;
        unsigned count = detail_sprites.size();
        for (; i < count; ++i) {
            unsigned alpha = static_cast<int>(fade_alpha * 255.0);
            detail_sprites[i].set_color((alpha << 24) | 0x00ffffffu);
        }
    }

    {
        unsigned i = 0;
        unsigned count = tile_sprites.size();
        for (; i < count; ++i) {
            unsigned alpha = static_cast<int>(fade_alpha * 255.0);
            tile_sprites[i].set_color((alpha << 24) | 0x00ffffffu);
        }
    }
}

void BackgroundBase::step_transition()
{
    unsigned count;
    unsigned i;
    switch (fade_state) {
    case FADE_IN:
        i = 0;
        fade_alpha += fade_alpha_delta;
        if (fade_alpha >= 1.0f) {
            fade_alpha = 1.0f;
            fade_state = FADE_OPAQUE;
        }
        {
            count = detail_sprites.size();
            for (; i < count; ++i) {
                unsigned alpha = static_cast<int>(fade_alpha * 255.0);
                detail_sprites[i].set_color((alpha << 24) | 0x00ffffffu);
            }
        }
        i = 0;
        {
            count = tile_sprites.size();
            for (; i < count; ++i) {
                unsigned alpha = static_cast<int>(fade_alpha * 255.0);
                tile_sprites[i].set_color((alpha << 24) | 0x00ffffffu);
            }
        }
        break;

    case FADE_OUT:
        i = 0;
        fade_alpha += fade_alpha_delta;
        if (fade_alpha <= 0.0f) {
            fade_alpha = 0.0f;
            fade_state = FADE_TRANSPARENT;
        }
        {
            count = detail_sprites.size();
            for (; i < count; ++i) {
                unsigned alpha = static_cast<int>(fade_alpha * 255.0);
                detail_sprites[i].set_color((alpha << 24) | 0x00ffffffu);
            }
        }
        i = 0;
        {
            count = tile_sprites.size();
            for (; i < count; ++i) {
                unsigned alpha = static_cast<int>(fade_alpha * 255.0);
                tile_sprites[i].set_color((alpha << 24) | 0x00ffffffu);
            }
        }
        break;
    }
}

} // namespace th105
