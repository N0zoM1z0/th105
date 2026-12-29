#pragma once

namespace th105 {
struct CInfoManagerBase;
struct WeatherScenery;

extern int g_announced_weather;
extern int g_battle_difficulty;
extern unsigned char g_stencil_reference;
extern unsigned char g_battle_stage;
extern WeatherScenery *g_weather_scenery;
extern int g_scenery_weather;
extern int g_scenery_weather_frames;
extern signed char g_foreground_fighter_slot;
extern CInfoManagerBase *g_info_manager;
extern int g_battle_frames;
extern int g_weather;
extern int g_weather_forecast;
extern short g_weather_timer;
} // namespace th105
