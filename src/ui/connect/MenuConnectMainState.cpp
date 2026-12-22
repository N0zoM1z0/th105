#include "input/InputButtonIndex.hpp"
#include <boost/regex.hpp>
#include "audio/IndexedSoundEvents.hpp"
#include "input/MenuInputRuntime.hpp"
// JP1.06a444830: complete connect main-state policy and owning regex lifetimes.
// See docs/BOOST_REGEX_REFERENCE_2026_10_31.md.
#include "MenuConnect.hpp"
#include "ui/menu/Menu.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "input/InputManager.hpp"
#include "platform/SystemUtilities.hpp"
#include <string>
#include <vector>
#include <stddef.h>
#include "input/DirectInputScanCodes.hpp"
extern "C" th105::CInputManager *g_active_menu_input;
extern "C" const char connect_main_select_prompt[] =
    "\x90\xda\x91\xb1\x90\xe6\x82\xf0\x91\x49\x91\xf0\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82"
    "\xa2";
extern "C" const char connect_main_join_suffix[]="\x20\x82\xd6\x90\xda\x91\xb1\x82\xb5\x82\xdc\x82\xb7";
extern "C" const char connect_main_regex[]="(\\d{1,3})\\.(\\d{1,3})\\.(\\d{1,3})\\.(\\d{1,3})\\:(\\d{1,5})";
namespace th105 {
// Current4449AC prepares the existing path/text service receiver for40D160.
typedef boost::regex EndpointRegex;
typedef boost::smatch EndpointMatches;
typedef boost::sub_match<std::string::const_iterator> RegexSubMatch;
typedef char CheckRegexSize[sizeof(EndpointRegex)==8?1:-1];
typedef char CheckSubMatchSize[sizeof(RegexSubMatch)==20?1:-1];
typedef char CheckMatchesSize[sizeof(EndpointMatches)==56?1:-1];
bool CMenuConnect::update_main_menu()
{
    HoldCounters *input=&g_active_menu_input->hold;
    if(main_cursor.update()) dispatch_indexed_event(SystemSoundCursor);
    if(input->buttons[InputButtonA]==1) {
        dispatch_indexed_event(SystemSoundConfirm);
        substate=JoinChooseEndpoint;
        switch(main_cursor.selection) {
        case ConnectItemHost:
            port=config->server_port;
            state=ConnectHost;
            begin_port_edit();
            break;
        case ConnectItemAddress:
            for(int i=0;i<4;++i)
                address[i]=config->remote_address[i];
            port=config->remote_port;
            state=ConnectJoinByAddress;
            begin_address_edit();
            break;
        case ConnectItemList:
            if(load_address_list()) {
                show_profile_result(connect_main_select_prompt);
                state=ConnectJoinFromList;
            }
            break;
        case ConnectItemHistory:
            if(load_history_list()) {
                show_profile_result(connect_main_select_prompt);
                state=ConnectJoinFromHistory;
            }
            break;
        case ConnectItemClipboard: {
            char clipboard[1024];
            g_module_path_text.read_clipboard(clipboard,sizeof(clipboard));
            std::string text(clipboard);
            EndpointRegex pattern(connect_main_regex,boost::regex::normal);
            EndpointMatches matches((std::allocator<RegexSubMatch>()));
            if(boost::regex_search(text,matches,pattern,boost::match_default)) {
                state=ConnectJoinFromClipboard;
                std::string message;
                message=matches.str(0)+connect_main_join_suffix;
                parse_endpoint(matches.str(0));
                show_profile_message(message.c_str(),true);
            }
            break;
        }
        case ConnectItemProfile:state=ConnectProfileSelect;break;
        case ConnectItemBack:return false;
        }
    } else if(input->buttons[InputButtonB]==1) {
        dispatch_indexed_event(SystemSoundCancel);
        return false;
    }
    if(is_menu_initial_press(ScanEscape,false,false,false)) {
        dispatch_indexed_event(SystemSoundCancel);
        return false;
    }
    return true;
}
}
