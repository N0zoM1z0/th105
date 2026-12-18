#include "RenderTimeline.hpp"

namespace th105 {

RenderTimelineEntry::RenderTimelineEntry()
{
    translate_x = 0.0f;
    translate_secondary_x = 0.0f;
    translate_y = 0.0f;
    duration = 1000;
    translate_secondary_y = 0.0f;
    red = 0xff;
    uv_width = 0.0f;
    color_57 = 0xff;
    uv_secondary_width = 0.0f;
    green = 0xff;
    uv_height = 0.0f;
    color_59 = 0xff;
    uv_secondary_height = 0.0f;
    blue = 0xff;
    color_5b = 0xff;
    scale_x = 1.0f;
    alpha = 0;
    scale_secondary_x = 1.0f;
    flag_55 = 0;
    scale_y = 1.0f;
    frame = 0;
    scale_secondary_y = 1.0f;
    rotation_z = 0.0f;
    rotation_secondary_z = 0.0f;
}

} // namespace th105
