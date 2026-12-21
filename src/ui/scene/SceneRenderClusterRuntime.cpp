#include "SceneRenderClusterRuntime.hpp"
#include "ui/scene/SceneTimelineCommands.hpp"
#include "audio/BgmPlayback.hpp"
#include <list>
#include <map>
#include <set>
#include <string>
#include <stddef.h>

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

namespace th105 {

typedef char SceneInterpolationEntry24_size[
    sizeof(SceneInterpolationEntry24) == 0x18 &&
    offsetof(SceneInterpolationEntry24, command_id) == 0x14 ? 1 : -1];
bool SceneRenderCluster::advance_timeline()
{
    notify_fired = 0;
    if (playback_start_ms == 0) {
        smoothed_elapsed_ms = 0;
        load_bgm_source(bgm_path.c_str());
        play_bgm(0);
        playback_start_ms = timeGetTime();
    } else {
        unsigned int clock_elapsed_ms = timeGetTime() - playback_start_ms;
        unsigned int next_elapsed_ms = (clock_elapsed_ms + smoothed_elapsed_ms + 16) >> 1;
        smoothed_elapsed_ms = next_elapsed_ms;
        if (next_elapsed_ms >= timeline_end_ms)
            return false;
    }

    for (SceneTimelineEntries::iterator it = values.begin();
         it != values.end();) {
        if (smoothed_elapsed_ms < it->start)
            break;

        if (it->command_id == TimelineNotify) {
            notify_fired = 1;
        } else {
            RenderTimelineEntry *object = objects.find(it->object_id)->second;

            switch (it->command_id) {
            case TimelineTranslateX:
                interpolate_scene_float(
                    &object->translate_x, &object->translate_secondary_x,
                    &*it,
                    smoothed_elapsed_ms);
                break;
            case TimelineTranslateY:
                interpolate_scene_float(
                    &object->translate_y, &object->translate_secondary_y,
                    &*it,
                    smoothed_elapsed_ms);
                break;
            case TimelineRed:
                interpolate_scene_byte(
                    &object->red, &object->color_57,
                    &*it,
                    smoothed_elapsed_ms);
                break;
            case TimelineGreen:
                interpolate_scene_byte(
                    &object->green, &object->color_59,
                    &*it,
                    smoothed_elapsed_ms);
                break;
            case TimelineBlue:
                interpolate_scene_byte(
                    &object->blue, &object->color_5b,
                    &*it,
                    smoothed_elapsed_ms);
                break;
            case TimelineUvWidth:
                interpolate_scene_float(
                    &object->uv_width, &object->uv_secondary_width,
                    &*it,
                    smoothed_elapsed_ms);
                break;
            case TimelineUvHeight:
                interpolate_scene_float(
                    &object->uv_height, &object->uv_secondary_height,
                    &*it,
                    smoothed_elapsed_ms);
                break;
            case TimelineAlpha:
                interpolate_scene_byte(
                    &object->alpha, &object->flag_55,
                    &*it,
                    smoothed_elapsed_ms);
                break;
            case TimelineScaleX:
                interpolate_scene_float(
                    &object->scale_x, &object->scale_secondary_x,
                    &*it,
                    smoothed_elapsed_ms);
                break;
            case TimelineScaleY:
                interpolate_scene_float(
                    &object->scale_y, &object->scale_secondary_y,
                    &*it,
                    smoothed_elapsed_ms);
                break;
            case TimelineRotate:
                interpolate_scene_float(
                    &object->rotation_z, &object->rotation_secondary_z,
                    &*it,
                    smoothed_elapsed_ms);
                break;
            default:
                break;
            }
        }

        if (smoothed_elapsed_ms >= it->end)
            it = values.erase(it);
        else
            ++it;
    }

    for (std::list<RenderTimelineEntry>::iterator it = records.begin();
         it != records.end(); ++it)
        it->frame = smoothed_elapsed_ms / static_cast<unsigned int>(it->duration);

    return true;
}

} // namespace th105
