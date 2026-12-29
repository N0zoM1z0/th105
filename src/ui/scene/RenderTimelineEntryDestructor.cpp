// 0x0041EC10: releases the owned texture handles before the deque.
#include "RenderTimeline.hpp"
#include "ui/scene/Title.hpp"
namespace th105 {
RenderTimelineEntry::~RenderTimelineEntry()
{
    while (texture_handles.size() != 0) {
        g_title_resource_manager.release_title_resource_handle(texture_handles.front());
        texture_handles.pop_front();
    }
}
}
