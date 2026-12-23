#include "BattleCamera.hpp"
#include "battle/CardRewards.hpp"
#include "battle/WeatherIds.hpp"
#include "battle/info/InfoManager.hpp"
#include "SharedBattle.hpp"
#include "battle/BattleState.hpp"

namespace th105 {

struct BattleObjectManager;
struct WeatherScenery;
struct FighterRoster;
struct InfoManager;

BattleCamera g_battle_camera;
FighterRoster *g_fighter_roster;
PracticeSettings *g_practice_settings;
CEffectManager<EffectObject> *g_battle_effect_pool;
BgmBannerActionMap g_bgm_banner_actions;
BattleObjectManager *g_battle_object_manager;
WeatherScenery *g_weather_scenery;
CInfoManagerBase *g_info_manager;
unsigned char g_stencil_reference;
signed char g_foreground_fighter_slot;

int g_battle_difficulty;
int g_battle_frames;
unsigned char g_card_reward_rolls;
int g_weather;
int g_weather_forecast;
short g_weather_timer;
unsigned char g_battle_stage;
int g_announced_weather;
int g_scenery_weather = WEATHER_NONE;
int g_scenery_weather_frames;

} // namespace th105
