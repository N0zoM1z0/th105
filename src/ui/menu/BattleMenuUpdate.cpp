// JP1.06a 0x4407E0: CMenuBattle update.
#include "ui/menu/BattleMenu.hpp"
#include "battle/GameMode.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/MenuInputRuntime.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/profile/ProfileSubmenus.hpp"
#include "input/InputManager.hpp"
#include "input/InputSelection.hpp"
#include "config/GameConfig.hpp"
#include <vector>
extern "C" th105::CInputManager *g_active_menu_input;
extern "C" const char battle_save_select_prompt[], battle_save_title_prompt[], battle_save_success[];
namespace th105 {
void __cdecl install_menu_object(void *);
void refresh_continue_network_state();
struct BattlePauseOwner {
 unsigned char prefix_00[0x84];
 int end_pending;
};
struct BattlePauseConfig {
 unsigned char prefix_00[0x71];
 unsigned char auto_save;
};
#define ENTRY menu_entries[cursor_50.selection]
bool CMenuBattle::update()
{
 if(reinterpret_cast<BattlePauseOwner *>(owner_74)->end_pending) return true;
 HoldCounters *input=&g_active_menu_input->hold;
 switch(state_04) {
 case 0:
  if(cursor_50.update()) dispatch_indexed_event(39);
  if(input->buttons[0]==1) {
   dispatch_indexed_event(40);
   switch(ENTRY) {
   case 0:return false;
   case 1:
    install_menu_object(new CProfileKeyConfig(get_player_slot_record(0),0));
    return true;
   case 2:
    install_menu_object(new CProfileKeyConfig(get_player_slot_record(1),1));
    return true;
   case 3:
   case 4:
    if(get_session_setup_option()==SESSION_REPLAY_RECORD) {
     if(reinterpret_cast<BattlePauseConfig *>(get_game_config())->auto_save) {
      refresh_continue_network_state();
      if(ENTRY==3) reinterpret_cast<BattlePauseOwner *>(owner_74)->end_pending=1;
      else reinterpret_cast<BattlePauseOwner *>(owner_74)->end_pending=2;
      return true;
     } else {
      state_04=static_cast<signed char>(ENTRY)*10;
      if(ENTRY==3) show_profile_message(battle_save_select_prompt,false);
      else show_profile_message(battle_save_title_prompt,false);
      return true;
     }
    }
    if(ENTRY==3) reinterpret_cast<BattlePauseOwner *>(owner_74)->end_pending=1;
    else reinterpret_cast<BattlePauseOwner *>(owner_74)->end_pending=2;
    return true;
   }
  } else if(input->buttons[1]==1 || is_menu_initial_press(1,false,false,false)) {
   dispatch_indexed_event(41);
   return false;
  }
  break;
 case 30:
 case 40:
  switch(update_profile_message()) {
  case MESSAGE_FIRST_CHOICE:
   ++state_04;
   refresh_continue_network_state();
   show_profile_result(battle_save_success);
   return true;
  case MESSAGE_SECOND_CHOICE:
   if(state_04==30) reinterpret_cast<BattlePauseOwner *>(owner_74)->end_pending=1;
   else reinterpret_cast<BattlePauseOwner *>(owner_74)->end_pending=2;
   // Declining requests the transition, then clears the prompt state.
  case MESSAGE_CANCELLED:
   state_04=0;
   return true;
  }
  break;
 case 31:
 case 41:
  if(update_profile_confirmation()) {
   if(state_04==31) reinterpret_cast<BattlePauseOwner *>(owner_74)->end_pending=1;
   else reinterpret_cast<BattlePauseOwner *>(owner_74)->end_pending=2;
  }
  break;
 }
 return true;
}
}
