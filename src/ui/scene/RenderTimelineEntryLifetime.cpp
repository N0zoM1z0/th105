#include "RenderTimeline.hpp"

namespace th105 {

RenderTimelineEntry::RenderTimelineEntry()
{
    translate_x = 0.0f;
    translate_base_x = 0.0f;
    translate_y = 0.0f;
    frame_interval_ms = 1000;
    translate_base_y = 0.0f;
    red = 0xff;
    uv_width = 0.0f;
    red_base = 0xff;
    uv_base_width = 0.0f;
    green = 0xff;
    uv_height = 0.0f;
    green_base = 0xff;
    uv_base_height = 0.0f;
    blue = 0xff;
    blue_base = 0xff;
    scale_x = 1.0f;
    alpha = 0;
    scale_base_x = 1.0f;
    alpha_base = 0;
    scale_y = 1.0f;
    frame_number = 0;
    scale_base_y = 1.0f;
    rotation_z = 0.0f;
    rotation_base_z = 0.0f;
}

} // namespace th105
