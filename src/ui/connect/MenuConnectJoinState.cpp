// JP1.06a connect-menu middle states, exact.
#include "battle/GameMode.hpp"
#include "engine/SceneIds.hpp"
#include "ui/connect/MenuConnectStateRuntime.hpp"
namespace th105 {
extern "C" const char connect_play_prompt[],connect_connecting_message[],connect_watch_instead_prompt[],
 connect_failed_message[],connect_match_in_progress_message[],connect_no_match_message[],connect_watching_refused_message[];
bool CMenuConnect::update_join()
{
 switch(substate) {
 case 0:
  switch(state) {
  case 2:update_join_address();break;
  case 3:case 4:update_join_list();break;
  case 5:update_join_clipboard();break;
  default:break;
  }
  break;
 case 1:
  show_profile_message(connect_play_prompt,true);
  substate=2;
  break;
 case 2:
  guides[3].visible=true;
  switch(update_profile_message()) {
  case MESSAGE_CANCELLED:state=0;break;
  case MESSAGE_FIRST_CHOICE:
   substate=3;join_as_player=1;
   show_profile_result(connect_connecting_message);start_joining();break;
  case MESSAGE_SECOND_CHOICE:
   substate=6;join_as_player=0;
   show_profile_result(connect_connecting_message);start_joining();break;
  default:break;
  }
  break;
 case 3: {
  guides[4].visible=true;
  CNetworkUDP &transport = network->transport;
  const int status = transport.status();
  switch(status) {
  case 9:
   switch(network->option_bits) {
   case 0:substate=10;show_profile_result(connect_match_in_progress_message);break;
   case 1:substate=5;show_profile_message(connect_watch_instead_prompt,true);break;
   default:substate=10;show_profile_result(connect_failed_message);break;
   }
   break;
  case 6:substate=10;show_profile_result(connect_failed_message);break;
  case 0:
   dispatch_indexed_event(0x28);g_scene_mode=SceneSelectCL;g_next_scene_mode=GAME_MODE_NETWORK_CLIENT;
   remember_endpoint();substate=-1;return true;
  default:break;
  }
  if(g_active_menu_input->hold.buttons[1]==1 || is_menu_initial_press(1,0,0,0)) {
   dispatch_indexed_event(0x29);state=0;hide_profile_message();
   clear_network_session();network=0;
  }
  break;
 }
 case 5:
  guides[3].visible=true;
  switch(update_profile_message()) {
  case MESSAGE_CANCELLED:case MESSAGE_SECOND_CHOICE:
   state=0;clear_network_session();network=0;break;
  case MESSAGE_FIRST_CHOICE:
   substate=6;join_as_player=0;
   show_profile_result(connect_connecting_message);start_joining();break;
  default:break;
  }
  break;
 case 6: {
  guides[4].visible=true;
  CNetworkUDP &transport = network->transport;
  const int status = transport.status();
  switch(status) {
  case 9:
   switch(network->option_bits) {
   default:show_profile_result(connect_failed_message);substate=10;break;
   case 1:show_profile_result(connect_no_match_message);substate=10;break;
   case 0:show_profile_result(connect_watching_refused_message);substate=10;break;
   }
   break;
  case 6:substate=10;show_profile_result(connect_failed_message);break;
  case 0:
   dispatch_indexed_event(0x28);g_scene_mode=SceneLoadingWatch;g_next_scene_mode=GAME_MODE_NETWORK_WATCH;
   remember_endpoint();substate=-1;return true;
  default:break;
  }
  if(g_active_menu_input->hold.buttons[1]==1 || is_menu_initial_press(1,0,0,0)) {
   dispatch_indexed_event(0x29);state=0;hide_profile_message();
   clear_network_session();network=0;
  }
  break;
 }
 case 10:
  guides[7].visible=true;
  if(update_profile_confirmation()) {
   state=0;clear_network_session();network=0;
  }
  break;
 default:break;
 }
 return true;
}
}
