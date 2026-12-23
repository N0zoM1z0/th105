#include "engine/SceneIds.hpp"
#include "NetworkOwners.hpp"
#include "input/ReplayStorage.hpp"

namespace th105 {

extern "C" {
unsigned int g_network_frame_tick;
}

// Paces the client's frames against the buffered server input. A watcher
// instead follows the replay frames it has received.
bool CNetworkClient::advance_frame()
{
    if (wait_frames) {
        --wait_frames;
        return false;
    }
    if (watching == 1) {
        input_lock.enter();
        unsigned int local_frame = replay_values.size();
        input_lock.leave();
        if (replay_end > 0) {
            ReplayStorage *peer = replay_storage;
            peer->control_queue_lock.enter();
            unsigned int remote_count = peer->selected_slot->controls.size();
            peer->control_queue_lock.leave();
            if (local_frame - remote_count + 30 >= replay_end)
                set_peer_scene(SceneSelect);
        }
        ReplayStorage *peer = replay_storage;
        peer->control_queue_lock.enter();
        unsigned int remote_count = peer->selected_slot->controls.size();
        peer->control_queue_lock.leave();
        if (remote_count > 2) {
            if (pacing) {
                if (remote_count > 64) {
                    recovery_frames = 30;
                    return true;
                }
                if (remote_count < 4) {
                    ++wait_frames;
                    recovery_frames = 0;
                    pacing = 0;
                    return false;
                }
                if (recovery_frames) {
                    --recovery_frames;
                    return true;
                }
            } else {
                pacing = 1;
                return true;
            }
        } else if (!pacing) {
            wait_frames = 4;
            pacing = 0;
            return false;
        }
        pacing = 0;
        return false;
    }
    input_lock.enter();
    int queued = endpoints[0].delayed_inputs.size();
    input_lock.leave();
    if (queued) {
        if (pacing) {
            if (queued >= delay + 1) {
                ++frame_counters.ahead;
                if (pacing > 1) {
                    pacing = 0;
                    return false;
                }
            } else {
                pacing = 0;
                if (queued < delay) {
                    ++frame_counters.behind;
                    ++wait_frames;
                }
                return false;
            }
        }
        input_lock.enter();
        endpoints[0].advance_delay_queue();
        endpoints[1].advance_delay_queue();
        input_lock.leave();
        unsigned int tick = g_network_frame_tick;
        ++pacing;
        g_network_frame_tick = ++tick;
        if (tick == 60) {
            frame_counters.sample();
            frame_counters.behind = 0;
            frame_counters.ahead = 0;
            g_network_frame_tick = 0;
        }
        return true;
    }
    if (!pacing) {
        ++frame_counters.behind;
        wait_frames = delay;
    }
    pacing = 0;
    return false;
}

} // namespace th105
