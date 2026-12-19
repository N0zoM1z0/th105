#include "ui/profile/PlayerSlotRecord.hpp"
#include "network/NetworkOwners.hpp"

namespace th105 {

struct ReplayInputStorageView {
    void build_replay_filename(
        char *output,
        const char *player0_name,
        const char *player1_name);
    void save_replay(const char *path);
};

// This caller uses the storage directly; unlike the accessor TU, the target
// emits a memory CMP and therefore does not see this object through volatile.
extern unsigned g_session_setup_option;
extern unsigned char g_player2_input_storage[];

void refresh_continue_network_state()
{
    if (g_session_setup_option != 1)
        return;

    char path[260];
    ReplayInputStorageView *replay =
        reinterpret_cast<ReplayInputStorageView *>(g_player2_input_storage);
    if (g_network_session != 0) {
        replay->build_replay_filename(
            path,
            g_network_session->profile.names[0],
            g_network_session->profile.names[1]);
    } else {
        replay->build_replay_filename(
            path,
            g_player_slot_records[0].string_0b4.c_str(),
            g_player_slot_records[1].string_0b4.c_str());
    }
    replay->save_replay(path);
}

} // namespace th105
