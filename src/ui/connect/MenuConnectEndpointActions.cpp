// JP1.06a endpoint action wrappers. The genuine VC8 swprintf header supplies its private count argument.
#include "ui/connect/MenuConnectStateRuntime.hpp"
#include <wchar.h>
#include <string.h>
extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *,const char *,...);
namespace th105 {
void CMenuConnect::update_join_clipboard()
{
 switch(update_profile_message()) {
 case MESSAGE_CANCELLED:case MESSAGE_SECOND_CHOICE:state=ConnectMain;break;
 case MESSAGE_FIRST_CHOICE:
  swprintf(endpoint_text,260,L"%S",host.c_str());
  substate=JoinPromptRole;
  break;
 default:break;
 }
}
void CMenuConnect::update_join_list()
{
 guides[6].visible=true;
 switch(select_list_entry()) {
 case MenuEditCancelled:state=ConnectMain;break;
 case MenuEditConfirmed:
  swprintf(endpoint_text,260,L"%S",host.c_str());
  substate=JoinPromptRole;
  break;
 default:break;
 }
}
void CMenuConnect::update_join_address()
{
 guides[2].visible=true;
 switch(edit_address()) {
 case MenuEditCancelled:state=ConnectMain;break;
 case MenuEditConfirmed: {
  char text[260];
  swprintf(endpoint_text,260,L"%d.%d.%d.%d",
   address[0],address[1],address[2],address[3]);
  wsprintfA(text,"%d.%d.%d.%d",
   address[0],address[1],address[2],address[3]);
  host.assign(text,strlen(text));
  for(int i=0;i<4;++i)
   config->remote_address[i]=address[i];
  config->remote_port=port;
  substate=JoinPromptRole;
  break;
 }
 default:break;
 }
}
}
