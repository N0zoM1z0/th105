// Native JP1.06a font owner: canonical lifecycle/configuration source.
#include "TextFontOwner.hpp"

namespace th105 {
TextFontOwner194::TextFontOwner194()
{
    render_dc = 0;
    render_font = 0;
    previous_font = 0;
    surface_cursor = 0;
    active_color = 0;
    base_color = 0;
}
TextFontOwner194::~TextFontOwner194()
{
    while (!temporary_colors.empty()) {
        delete[] temporary_colors.front();
        temporary_colors.pop_front();
    }
    if (base_color) {
        delete[] base_color;
        base_color = 0;
    }
}
void TextFontOwner194::configure(const TextFontConfig128 *config)
{
    config_00c = *config;
    if (config_00c.colors[0] == config_00c.colors[1] &&
        config_00c.colors[2] == config_00c.colors[3] &&
        config_00c.colors[4] == config_00c.colors[5]) {
        fallback_color = (config_00c.colors[0] << 16) |
            (config_00c.colors[2] << 8) | config_00c.colors[4];
    } else {
        if (base_color)
            delete[] base_color;
        base_color = new unsigned[config_00c.height_108];
        int last = config_00c.height_108 - 1;
        for (int y = 0; y <= last; ++y) {
            base_color[y] =
                (((config_00c.colors[1] - config_00c.colors[0]) * y / last +
                  config_00c.colors[0]) << 16) |
                (((config_00c.colors[3] - config_00c.colors[2]) * y / last +
                  config_00c.colors[2]) << 8) |
                ((config_00c.colors[5] - config_00c.colors[4]) * y / last +
                  config_00c.colors[4]);
        }
        active_color = base_color;
    }
    while (!temporary_colors.empty()) {
        delete[] temporary_colors.front();
        temporary_colors.pop_front();
    }
}

}
