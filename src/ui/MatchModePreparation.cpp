// JP1.06a title/result match setup; canonical exact 286/286.
#include "input/InputSelectionInitialization.cpp"
#include "ui/ScenarioMatchPreparation.cpp"
#include "battle/GameMode.hpp"
namespace th105 {
// Method-facing network prefix. No allocation/full-owner-size claim.
struct NetworkMatchPreparationView {
 unsigned char prefix[0x1f0];
 CInputManager *primary_1f0;
 unsigned unknown_1f4;
 CInputManager *alternate_1f8;
 unsigned char middle_1fc[0x4b8];
 void *local_input_6b4;
 void bind_result_input(void *,void *);
};
extern CNetworkBase *g_network_session;
extern unsigned char g_player2_input_storage[];
// Ordinary views here preserve the observed common input-selection suffix.
// Other accessor TUs retain their own visibility/qualification hypotheses.
extern unsigned g_session_setup_option;
unsigned char __cdecl start_async_engine_scene_load(int);
void __cdecl prepare_title_match_mode(int mode,int option)
{
 g_match_setup.sides_08[1].character_key_00=1;
 g_match_setup.random_4c[2]=1;
 g_match_setup.sides_08[0].character_key_00=0;
 g_match_setup.stage_04=0;
 g_match_setup.random_4c[0]=0;
 g_match_setup.random_4c[1]=0;
 g_game_mode=static_cast<GameMode>(mode);
 g_session_setup_option=option;
 g_selected_inputs[0]=0;
 g_selected_input_sources[0]=-2;
 g_selected_inputs[1]=0;
 g_selected_input_sources[1]=-2;
 rebind_selected_input_43b640(0,0);
 switch(g_game_mode) {
 case 4: case 5:
  reinterpret_cast<NetworkMatchPreparationView *>(g_network_session)->bind_result_input(g_selected_inputs[0],g_player_slot_records);
  reinterpret_cast<NetworkMatchPreparationView *>(g_network_session)->local_input_6b4=g_player2_input_storage;
  g_selected_inputs[0]=reinterpret_cast<NetworkMatchPreparationView *>(g_network_session)->primary_1f0;
  g_selected_inputs[1]=reinterpret_cast<NetworkMatchPreparationView *>(g_network_session)->alternate_1f8;
  break;
 case 6:
  reinterpret_cast<NetworkMatchPreparationView *>(g_network_session)->bind_result_input(g_selected_inputs[0],g_player_slot_records);
  reinterpret_cast<NetworkMatchPreparationView *>(g_network_session)->local_input_6b4=g_player2_input_storage;
  break;
 }
 start_async_engine_scene_load(2);
}
}
