#pragma once

// RTTI tag without instance storage: at +4 of ScenarioData and at +0x130 of
// AnimationObject. Its methods announce the weather and move the stage
// background.
namespace th105 {
struct BattleObjectManager;
}

class Environment {
public:
    // 0x00434DE0: request the stage background and select its weather sky.
    void change_stage(int stage_id, int fade_ticks);
    void announce_weather(int weather_id);
    void announce_weather_forecast(int weather_id);
    // 0x00434E10: offset the stage background (screen shake and the like).
    th105::BattleObjectManager *set_background_offset(float x, float y);
    // 0x00435CE0: set the weather (14 picks one at random), announcing it
    // when publish is set.
    void set_weather(int weather_id, unsigned char announce);
    // 0x00434EE0: set the stage surface height over [begin_x, end_x].
    void fill_stage_surface_range(float begin_x, float end_x, float height);
};
