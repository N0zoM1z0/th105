// JP1.06a 0x446860: replay browse policy.
#include "ui/replay/ReplayMenu.hpp"
#include "ui/design/DesignObjects.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "ui/replay/ReplayHeaderService.hpp"
#include "input/InputManager.hpp"
extern "C" th105::CInputManager *g_active_menu_input;
extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *,const char *,...);
namespace th105 {
bool CMenuReplay::update_browse_state()
{
    HoldCounters *input=&g_active_menu_input->hold;
    if(input->horizontal==1) {
        dispatch_indexed_event(39);
        file_cursor.move_page_forward();
    } else if(input->horizontal==-1) {
        dispatch_indexed_event(39);
        file_cursor.move_page_backward();
    } else if(file_cursor.update()) dispatch_indexed_event(39);
    if(input->buttons[0]==1) {
        dispatch_indexed_event(40);
        if(replay_list.row_is_directory(file_cursor.selection)) {
            entries.push_back(file_cursor.selection);
            replay_list.enter_directory(file_cursor.selection);
            refresh_file_list();
        } else if(replay_list.row_at(file_cursor.selection)) {
            const char *name=replay_list.row_at(file_cursor.selection)->c_str();
            const char *directory=replay_list.current_directory()->c_str();
            char path[260];
            wsprintfA(path,"%s/%s",directory,name);
            if(get_replay_header_service()->load_recording(path)) g_scene_mode=6;
        }
        return 1;
    } else if(input->buttons[1]==1) {
        dispatch_indexed_event(41);
        if(replay_list.go_parent_directory()) {
            state_04=0;
            items[1]->set_color(0xffffffffu);
            items[2]->set_color(0xffffffffu);
        } else {
            file_cursor.selection=entries.back();
            entries.pop_back();
            refresh_file_list();
        }
    }
    return 1;
}
}
