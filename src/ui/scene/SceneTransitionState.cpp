#include "SceneTransitionState.hpp"
#include "ui/scene/SceneTransitionState.hpp"

namespace th105 {

BattleThreadHandle g_async_scene_thread;
int g_async_scene_load_request;
float g_scene_fade_value;
float g_scene_fade_delta;
unsigned g_scene_fade_color;

int get_async_scene_load_request()
{
    return g_async_scene_load_request;
}

void start_scene_fade_out(unsigned int color, int duration)
{
    if (duration > 0) {
        g_scene_fade_color = color;
        g_scene_fade_delta = -1.0 / duration;
    } else {
        g_scene_fade_value = 0.0f;
        g_scene_fade_color = color;
        g_scene_fade_delta = 0.0f;
    }
}

void start_scene_fade_in(unsigned int color, int duration)
{
    if (duration > 0) {
        g_scene_fade_color = color;
        g_scene_fade_delta = 1.0 / duration;
    } else {
        g_scene_fade_value = 1.0f;
        g_scene_fade_color = color;
        g_scene_fade_delta = 0.0f;
    }
}

bool is_scene_fade_in_progress()
{
    return g_scene_fade_delta > 0.0f;
}

} // namespace th105
