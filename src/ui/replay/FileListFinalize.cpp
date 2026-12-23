// CFileList::finalize: prepares the pages for rendering.
#include "ui/replay/FileList.hpp"
#include "ui/scene/Title.hpp"
#include "assets/TextFontOwner.hpp"
#include "ui/design/Tile.hpp"
#include <string.h>
#include "ui/profile/PlayerSlotStorage.hpp"
extern template __declspec(noinline) void std::deque<unsigned>::push_back(const unsigned &);
extern template __declspec(noinline) std::string &std::string::assign(const char *, std::size_t);

namespace th105 {
void CFileList::finalize()
{
    TextFontOwner owner;
    TextFontConfig config;
    strcpy_s(config.face_name, 256, profile_ui_effect_label);
    config.height = 14;
    config.weight = 300;
    config.gradient.top_red = 255;
    config.gradient.bottom_red = 160;
    config.gradient.top_green = 255;
    config.gradient.bottom_green = 160;
    config.gradient.top_blue = 255;
    config.gradient.bottom_blue = 255;
    config.spacing_x = 0;
    config.spacing_y = 2;
    config.outline = 1;
    owner.configure(&config);
    std::string text;
    std::deque<std::string>::iterator current = rows.begin();
    for (unsigned i = 0; i < handles.size(); ++i)
        g_title_resource_manager.release_title_resource_handle(handles[i]);
    handles.clear();
    render_items.clear();
    if (current == rows.end())
        return;
    unsigned max_width = 0;
    unsigned count = 0;
    while (true) {
        unsigned width = format_item(&text, current);
        if (max_width < width)
            max_width = width;
        text.append("<br>", 4);
        ++current;
        ++count;
        if (count >= 16 || current == rows.end()) {
            DesignTextureHandle handle = g_title_resource_manager.create_text_texture(
                text.c_str(), &owner, max_width * 7 + 4, 256, 0, 0);
            handles.push_back(handle.value);
            CTile tile;
            tile.set_texture(handle.value, 0, 0, max_width * 7 + 4, 16);
            render_items.push_back(tile);
            text.assign("", 0u);
            count = 0;
            max_width = 0;
            if (current == rows.end())
                break;
        }
    }
}
}
