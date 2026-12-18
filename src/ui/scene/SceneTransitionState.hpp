#pragma once

#include "platform/BattleThreadHandle.hpp"

namespace th105 {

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
