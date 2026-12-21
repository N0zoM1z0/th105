#include "MenuContinueEnd.hpp"
#include "ContinueReplaySave.hpp"
#include "battle/BattleManagerStory.hpp"
#include "ui/profile/ProfileUiInfrastructure.hpp"
#include "config/GameConfig.hpp"
#include "input/InputSelection.hpp"

extern "C" const char menu_continue_design_path[];
extern "C" const char menu_end_design_path[];

namespace th105 {

CMenuContinue::CMenuContinue(CBattleManagerStory *owner) : story_owner(owner)
{
    design.load(menu_continue_design_path);
    if (owner->continued == 0) {
        if (get_game_config()->auto_save_replay != 0)
            save_recorded_replay();
        else {
            state = SHOW_REPLAY_PROMPT;
            return;
        }
    }
    state = SHOW_CONTINUE_PROMPT;
}

CMenuContinue::~CMenuContinue()
{
    design.virtual_cleanup();
}

CMenuEnd::CMenuEnd(CBattleManagerBase *owner) : battle_owner(owner)
{
    design.load(menu_end_design_path);
    state = WAIT_DISMISSAL;
    initialize_runtime();
    hide_profile_message();
    if (get_network_session() != 0)
        g_profile_network_pair = 1;
}

CMenuEnd::~CMenuEnd()
{
    g_profile_network_pair = 0;
    design.virtual_cleanup();
}

} // namespace th105
