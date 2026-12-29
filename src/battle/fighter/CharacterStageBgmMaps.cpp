#include "CharacterStageBgmMaps.hpp"
#include "battle/effects/WeatherBanners.hpp"

namespace th105 {

extern "C" {
CharacterNameMap g_scenario_event_name_map;
}
CharacterByteMap g_character_stages;
CharacterByteMap g_character_bgms;
WeatherBannerMap g_weather_banner_effects;

} // namespace th105
