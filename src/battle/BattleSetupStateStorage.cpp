#include "BattleCamera.hpp"
#include "battle/CardRewards.hpp"
#include "battle/WeatherIds.hpp"
#include "battle/info/InfoManager.hpp"
#include "SharedBattleRuntime.hpp"
#include "battle/BattleState.hpp"

namespace th105 {

struct BattleObjectManager;
struct EventEffectStateData;
struct FighterPhaseContext;
struct InfoManager;

BattleCamera g_battle_camera;
FighterPhaseContext *g_fighter_phase_context;
PracticeSettings *g_practice_settings;
CEffectManager<EffectObject> *g_battle_effect_pool;
BgmBannerActionMap g_bgm_banner_actions;
BattleObjectManager *g_battle_object_manager;
EventEffectStateData *g_event_effect_state;
CInfoManagerBase *g_info_manager;
unsigned char g_battle_render_pass;
signed char g_foreground_fighter_slot;

int g_battle_difficulty;
int g_pair_state;
unsigned char g_card_reward_rolls;
int g_weather;
int g_weather_forecast;
short g_weather_timer;
unsigned char g_battle_stage;
int g_announced_weather;
int g_event_runtime_state = WEATHER_NONE;
int g_event_runtime_zero;

} // namespace th105
