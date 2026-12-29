#include "battle/background/BackgroundBase.hpp"
#include "ui/scene/Title.hpp"

namespace th105 {

BackgroundBase::BackgroundBase()
    : tile_texture_handles(), tile_sprites(), detail_texture_handles(), detail_sprites()
{
    draw_offset_x = draw_offset_y = fade_alpha = rgb_adjust_red = rgb_adjust_green =
        rgb_adjust_blue = 0.0f;
}

BackgroundBase::~BackgroundBase()
{
    for (unsigned i = 0; i < detail_texture_handles.size(); ++i)
        g_title_resource_manager.release_title_resource_handle(detail_texture_handles[i].value);
    for (unsigned i = 0; i < tile_texture_handles.size(); ++i)
        g_title_resource_manager.release_title_resource_handle(tile_texture_handles[i].value);
}

} // namespace th105
