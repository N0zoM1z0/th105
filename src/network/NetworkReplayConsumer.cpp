#include "NetworkOwners.hpp"
#include "network/packets/NetworkReplayPacket.hpp"

namespace th105 {

struct ReplayInputSinkView { void append(unsigned short); };

// A watcher's replay frames, newest first, enter both the session's replay
// and the replay storage that drives the match.
void CNetworkClient::consume_replay(ReplayPacket28 *packet)
{
 if(packet->tag_010!=ack_sequence) {
  set_peer_scene(3);
  return;
 }
 unsigned count=packet->sequence_008-replay_sequence;
 replay_end=packet->metadata;
 if(count<=packet->values_014.size()) {
  replay_sequence=packet->sequence_008;
  while(count) {
   --count;
   input_lock.enter();
   unsigned short value=packet->values_014[count];
   replay_values.push_back(value);
   input_lock.leave();
   reinterpret_cast<ReplayInputSinkView *>(replay_storage)->append(value);
  }
 }
}

} // namespace th105
