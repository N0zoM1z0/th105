#include "GlobalBattlePairState.hpp"

namespace th105 {

struct BattleObjectManager;
struct EventEffectStateData;
struct InfoManager;

GlobalBattlePairState g_global_battle_setup_state;
BattleObjectManager *g_battle_object_manager;
EventEffectStateData *g_event_effect_state;
InfoManager *g_info_manager;
unsigned char g_battle_render_pass;

int g_fighter_state_4b8_default;
int g_secondary_event_effect_id;
short g_info_mode_value_6fa88c;
unsigned char g_battle_transition_mode;
int g_event_effect_id;
int g_event_runtime_state = 16;
int g_event_runtime_zero;

} // namespace th105
