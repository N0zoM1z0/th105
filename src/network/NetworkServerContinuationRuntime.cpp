#include "engine/SceneIds.hpp"
#include "NetworkOwners.hpp"
#include "network/packets/NetworkAckInfoPacket.hpp"

namespace th105 {

void CNetworkServer::reset_runtime()
{
    packet_lock.enter();
    CNetworkBase::reset_runtime();
    adaptive_delay = 2;
    delay_samples = 0;
    delay_sample_sum = 0;
    acked_frame_count = 0;
    packet_lock.leave();
}

bool CNetworkServer::advance_frame()
{
    input_lock.enter();
    if (endpoints[0].delayed_inputs.size() > static_cast<unsigned int>(adaptive_delay)) {
        endpoints[0].advance_delay_queue();
        endpoints[1].advance_delay_queue();
        input_lock.leave();
        return true;
    }
    input_lock.leave();
    return false;
}

// The client's ACK info carries its deck and combo buttons.
void CNetworkServer::consume_ack_info(const CDPP_ACK_INFO *packet)
{
    setup_lock.enter();
    setup.sides[1].deck = packet->decks[1];
    setup.sides[1].transition_link->direct_combo_buttons = packet->combo_buttons[1];
    export_pending = 1;
    setup_lock.leave();
}

bool CNetworkClient::export_setup(MatchSetup *destination)
{
    CCriticalSection *state_lock = &setup_lock;
    state_lock->enter();
    const unsigned char pending = export_pending;
    state_lock->leave();
    if (pending) {
        input_lock.enter();
        replay_values.clear();
        const bool player = watching == 0;
        replay_frames_received = 0;
        replay_end = 0;
        if (player) {
            ++match_serial;
            if (match_serial == 0)
                match_serial = 1;
        }
        input_lock.leave();

        state_lock->enter();
        destination->sides[0].character_key = setup.sides[0].character_key;
        destination->sides[0].player_index = setup.sides[0].player_index;
        destination->sides[0].palette = setup.sides[0].palette;
        destination->sides[0].fighter_category = setup.sides[0].fighter_category;
        destination->sides[0].deck = setup.sides[0].deck;
        destination->sides[0].transition_link = setup.sides[0].transition_link;
        destination->sides[1].character_key = setup.sides[1].character_key;
        destination->sides[1].player_index = setup.sides[1].player_index;
        destination->sides[1].palette = setup.sides[1].palette;
        destination->sides[1].fighter_category = setup.sides[1].fighter_category;
        destination->sides[1].deck = setup.sides[1].deck;
        destination->sides[1].transition_link = setup.sides[1].transition_link;
        destination->bgm_id = setup.bgm_id;
        destination->stage = setup.stage;
        destination->seed = setup.seed;
        const bool still_player = watching == 0;
        export_pending = 0;
        if (!still_player)
            set_peer_scene(SceneBattle);
        state_lock->leave();
        return true;
    }
    return false;
}

} // namespace th105
