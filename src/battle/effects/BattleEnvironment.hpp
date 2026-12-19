#pragma once

// Shared native RTTI tag. ScenarioData places it at +4 over its first member,
// while AnimationObject places it at +0x130 over its own state. It carries no
// instance storage. Its methods announce the weather and publish a shared
// pair on the battle object manager.
class Environment {
public:
    // 0x00434DE0: publish the stage and its music to the battle object
    // manager and the event effects.
    void set_stage_music(int stage, int value);
    void announce_weather(int value);
    void announce_weather_forecast(int event_id);
    void *set_global_pair(float first, float second);
    // 0x00435CE0: set the weather (14 picks one at random), announcing it
    // when publish is set.
    void set_weather(int mode, unsigned char publish);
    // 0x00434EE0: set the stage surface height over [begin_x, end_x].
    void fill_stage_surface_range(float begin_x, float end_x, float height);
};

namespace th105 {

// The 12 bytes at +0x130 as the per-character views lay them out.
struct BattleEnvironment : ::Environment {
    unsigned char storage_00[0x0c];
};

typedef char BattleEnvironmentSize[sizeof(BattleEnvironment) == 0x0c ? 1 : -1];

} // namespace th105
