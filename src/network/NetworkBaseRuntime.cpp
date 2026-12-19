#include "NetworkOwners.hpp"

namespace th105 {

CNetworkBase::~CNetworkBase()
{
}

// Each endpoint goes through one short-lived pointer: queue.clear() and
// reset_counters() consume the same element before the next one.
void CNetworkBase::reset_runtime()
{
    packet_lock.enter();
    input_lock.enter();
    input->reset_counters();

    NetworkInputEndpoint7C *endpoint = &endpoints[0];
    endpoint->queue_068.clear();
    endpoint->input_000.reset_counters();
    endpoint = &endpoints[1];
    endpoint->queue_068.clear();
    endpoint->input_000.reset_counters();

    wait_frames = 0;
    pacing = 0;
    frame_counters.ahead = 0;
    frame_counters.behind = 0;
    frame_counters.drift = 0;
    server_input = 0;
    client_input = 0;
    input_packet.sequence_008 = 0;
    input_packet.values_010.clear();
    export_pending = 0;
    ack_pending = 0;
    terminated = 0;
    input_lock.leave();
    packet_lock.leave();
}

} // namespace th105
