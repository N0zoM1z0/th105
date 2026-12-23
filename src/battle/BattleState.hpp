#pragma once

namespace th105 {
struct CInfoManagerBase;
struct EventEffectStateData;

extern int g_announced_weather;
extern int g_battle_difficulty;
extern unsigned char g_battle_render_pass;
extern unsigned char g_battle_stage;
extern EventEffectStateData *g_event_effect_state;
extern int g_event_runtime_state;
extern int g_event_runtime_zero;
extern signed char g_foreground_fighter_slot;
extern CInfoManagerBase *g_info_manager;
extern int g_pair_state;
extern int g_weather;
extern int g_weather_forecast;
extern short g_weather_timer;
} // namespace th105
