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
bool SceneRenderCluster::update_451400()
{
    notify_fired = 0;
    if (start_tick == 0) {
        elapsed_08 = 0;
        load_bgm_source(path_70.c_str());
        play_bgm(0);
        start_tick = timeGetTime();
    } else {
        unsigned int delta = timeGetTime() - start_tick;
        unsigned int elapsed = (delta + elapsed_08 + 16) >> 1;
        elapsed_08 = elapsed;
        if (elapsed >= end_time)
            return false;
    }

    for (SceneTimelineEntries::iterator it = values.begin();
         it != values.end();) {
        if (elapsed_08 < it->start)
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
                    elapsed_08);
                break;
            case TimelineTranslateY:
                interpolate_scene_float(
                    &object->translate_y, &object->translate_secondary_y,
                    &*it,
                    elapsed_08);
                break;
            case TimelineRed:
                interpolate_scene_byte(
                    &object->red, &object->color_57,
                    &*it,
                    elapsed_08);
                break;
            case TimelineGreen:
                interpolate_scene_byte(
                    &object->green, &object->color_59,
                    &*it,
                    elapsed_08);
                break;
            case TimelineBlue:
                interpolate_scene_byte(
                    &object->blue, &object->color_5b,
                    &*it,
                    elapsed_08);
                break;
            case TimelineUvWidth:
                interpolate_scene_float(
                    &object->uv_width, &object->uv_secondary_width,
                    &*it,
                    elapsed_08);
                break;
            case TimelineUvHeight:
                interpolate_scene_float(
                    &object->uv_height, &object->uv_secondary_height,
                    &*it,
                    elapsed_08);
                break;
            case TimelineAlpha:
                interpolate_scene_byte(
                    &object->alpha, &object->flag_55,
                    &*it,
                    elapsed_08);
                break;
            case TimelineScaleX:
                interpolate_scene_float(
                    &object->scale_x, &object->scale_secondary_x,
                    &*it,
                    elapsed_08);
                break;
            case TimelineScaleY:
                interpolate_scene_float(
                    &object->scale_y, &object->scale_secondary_y,
                    &*it,
                    elapsed_08);
                break;
            case TimelineRotate:
                interpolate_scene_float(
                    &object->rotation_z, &object->rotation_secondary_z,
                    &*it,
                    elapsed_08);
                break;
            default:
                break;
            }
        }

        if (elapsed_08 >= it->end)
            it = values.erase(it);
        else
            ++it;
    }

    for (std::list<RenderTimelineEntry>::iterator it = records.begin();
         it != records.end(); ++it)
        it->frame = elapsed_08 / static_cast<unsigned int>(it->duration);

    return true;
}

} // namespace th105
