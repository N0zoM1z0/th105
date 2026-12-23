#include "engine/SceneIds.hpp"
#include "NetworkOwners.hpp"
#include "network/packets/NetworkReplayPacket.hpp"
#include "input/ReplayStorage.hpp"

namespace th105 {

// A watcher's replay frames, newest first, enter both the session's replay
// and the replay storage that drives the match.
void CNetworkClient::consume_replay(CDPP_REPLAY *packet)
{
    if (packet->match_serial != match_serial) {
        set_peer_scene(SceneSelect);
        return;
    }
    unsigned count = packet->frame_count - replay_frames_received;
    replay_end = packet->replay_end;
    if (count <= packet->inputs.size()) {
        replay_frames_received = packet->frame_count;
        while (count) {
            --count;
            input_lock.enter();
            unsigned short value = packet->inputs[count];
            replay_values.push_back(value);
            input_lock.leave();
            replay_storage->queue_control_word(value);
        }
    }
}

} // namespace th105
