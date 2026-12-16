#include "GlobalBattlePairState.hpp"
#include "SharedBattleRuntime.hpp"

namespace th105 {

struct BattleObjectManager;
struct EventEffectStateData;
struct FighterPhaseContext;
struct InfoManager;

GlobalBattlePairState g_global_battle_setup_state;
FighterPhaseContext *g_fighter_phase_context;
PairInputState *g_pair_input_state;
CEffectManager<EffectObject> *g_battle_effect_pool;
std::map<unsigned int, unsigned short> g_info_effect_lookup_map;
BattleObjectManager *g_battle_object_manager;
EventEffectStateData *g_event_effect_state;
InfoManager *g_info_manager;
unsigned char g_battle_render_pass;
signed char g_fighter_phase_order_flag;

int g_match_identifier;
int g_pair_state;
unsigned char g_round_counter;
int g_fighter_state_4b8_default;
int g_secondary_event_effect_id;
short g_info_mode_value_6fa88c;
unsigned char g_battle_transition_mode;
int g_event_effect_id;
int g_event_runtime_state = 16;
int g_event_runtime_zero;

} // namespace th105
