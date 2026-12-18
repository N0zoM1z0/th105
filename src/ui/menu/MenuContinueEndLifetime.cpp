#include "MenuContinueEnd.hpp"
#include "ui/profile/ProfileUiInfrastructure.hpp"
#include "config/GameConfig.hpp"
#include "input/InputSelection.hpp"

extern "C" const char menu_continue_design_path[];
extern "C" const char menu_end_design_path[];

namespace th105 {

struct ContinueOwnerView {
    unsigned char unknown_000[0xa4];
    unsigned char active;
};

void refresh_continue_network_state();

CMenuContinue::CMenuContinue(void *owner) : owner_3c(owner)
{
    design.load(menu_continue_design_path);
    ContinueOwnerView *owner_view = static_cast<ContinueOwnerView *>(owner);
    if (owner_view->active == 0) {
        if (get_game_config()->continue_flag != 0)
            refresh_continue_network_state();
        else {
            state_04 = 0;
            return;
        }
    }
    state_04 = 10;
}

CMenuContinue::~CMenuContinue()
{
    design.virtual_cleanup();
}

CMenuEnd::CMenuEnd(void *owner) : owner_3c(owner)
{
    design.load(menu_end_design_path);
    state_04 = 0;
    initialize_runtime();
    hide_profile_message_43f8d0();
    if (get_network_session() != 0)
        g_profile_network_pair = 1;
}

CMenuEnd::~CMenuEnd()
{
    g_profile_network_pair = 0;
    design.virtual_cleanup();
}

} // namespace th105
