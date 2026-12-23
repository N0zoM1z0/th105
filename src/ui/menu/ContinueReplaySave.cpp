#include "ContinueReplaySave.hpp"
#include "ui/profile/PlayerSlotRecord.hpp"
#include "battle/GameMode.hpp"
#include "network/NetworkOwners.hpp"
#include "input/ReplayStorage.hpp"
#include "ui/menu/ContinueReplaySave.hpp"

namespace th105 {

// This caller uses the storage directly; unlike the accessor TU, the target
// emits a memory CMP and therefore does not see this object through volatile.

void save_recorded_replay()
{
    if (g_session_setup_option != SESSION_REPLAY_RECORD)
        return;

    char path[260];
    ReplayStorage *replay = &g_replay_storage;
    if (g_network_session != 0) {
        replay->build_filename(
            path,
            g_network_session->profile.names[0],
            g_network_session->profile.names[1]);
    } else {
        replay->build_filename(
            path,
            g_player_slot_records[0].display_name.c_str(),
            g_player_slot_records[1].display_name.c_str());
    }
    replay->save(path);
}

} // namespace th105
