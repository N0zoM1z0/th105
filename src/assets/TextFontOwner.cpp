// Font owner: construction, configuration and teardown.
#include "TextFontOwner.hpp"

namespace th105 {
TextFontOwner::TextFontOwner()
{
    render_dc = 0;
    render_font = 0;
    previous_font = 0;
    output_pixels = 0;
    active_color_rows = 0;
    base_color_rows = 0;
}
TextFontOwner::~TextFontOwner()
{
    while (!markup_color_rows.empty()) {
        delete[] markup_color_rows.front();
        markup_color_rows.pop_front();
    }
    if (base_color_rows) {
        delete[] base_color_rows;
        base_color_rows = 0;
    }
}
void TextFontOwner::configure(const TextFontConfig *settings)
{
    config = *settings;
    if (config.gradient.top_red == config.gradient.bottom_red &&
        config.gradient.top_green == config.gradient.bottom_green &&
        config.gradient.top_blue == config.gradient.bottom_blue) {
        solid_rgb = (config.gradient.top_red << 16) | (config.gradient.top_green << 8) |
                    config.gradient.top_blue;
    } else {
        if (base_color_rows)
            delete[] base_color_rows;
        base_color_rows = new unsigned[config.height];
        int last = config.height - 1;
        for (int y = 0; y <= last; ++y) {
            base_color_rows[y] =
                (((config.gradient.bottom_red - config.gradient.top_red) * y / last +
                  config.gradient.top_red)
                 << 16) |
                (((config.gradient.bottom_green - config.gradient.top_green) * y / last +
                  config.gradient.top_green)
                 << 8) |
                ((config.gradient.bottom_blue - config.gradient.top_blue) * y / last +
                 config.gradient.top_blue);
        }
        active_color_rows = base_color_rows;
    }
    while (!markup_color_rows.empty()) {
        delete[] markup_color_rows.front();
        markup_color_rows.pop_front();
    }
}

}
