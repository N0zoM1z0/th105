#pragma once

#include "platform/BattleThreadHandle.hpp"

namespace th105 {

// g_async_scene_load_request: what the loader thread is doing.
enum SceneLoadRequest {
    SceneLoadNone = 0,
    SceneLoadEventSounds = 1,
    SceneLoadModeResources = 2,
    SceneLoadMatch = 3,
    SceneLoadStoryOpponent = 4,
    SceneLoadBattleRelease = 5,
};

extern BattleThreadHandle g_async_scene_thread;
extern int g_async_scene_load_request;
extern float g_scene_fade_value;
extern float g_scene_fade_delta;
extern unsigned g_scene_fade_color;

unsigned char start_async_engine_scene_load(int scene);
int get_async_scene_load_request();
void start_scene_fade_out(unsigned int color, int duration);
void start_scene_fade_in(unsigned int color, int duration);
int is_scene_fade_in_progress();

} // namespace th105
