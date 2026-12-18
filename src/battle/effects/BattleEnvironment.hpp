#pragma once

// Shared native RTTI tag. ScenarioData places it at +4 over its first member,
// while AnimationObject places it at +0x130 over its own state. It carries no
// instance storage. Its methods announce the weather and publish a shared
// pair on the battle object manager.
class Environment {
public:
    void announce_weather(int value);
    void announce_weather_forecast(int event_id);
    void *set_global_pair(float first, float second);
};

namespace th105 {

// The 12 bytes at +0x130 as the per-character views lay them out.
struct BattleEnvironment : ::Environment {
    unsigned char storage_00[0x0c];
};

typedef char BattleEnvironmentSize[sizeof(BattleEnvironment) == 0x0c ? 1 : -1];

} // namespace th105
