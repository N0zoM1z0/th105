// JP1.06a replay consumer. Zero-extended input words enter an unsigned16-bit
// destination deque; the existing signed packet-word view is preserved.
#include "engine/CriticalSectionWrapper.hpp"
#include <deque>
#include <stddef.h>
namespace th105 {
struct ReplayInputPacketView {
 unsigned char prefix_00[8];
 unsigned sequence,metadata;
 unsigned char tag;
 unsigned char padding_11[3];
 std::deque<short> values;
};
struct ReplayInputSinkView { void append(unsigned short); };
class ReplayConsumerView {
public:
 virtual void slot00();virtual void slot04();virtual void slot08();
 virtual void slot0c();virtual void slot10();virtual void slot14();
 virtual void slot18();virtual void slot1c();virtual void slot20();
 virtual void slot24();virtual void slot28();virtual void reject(int);
 unsigned char gap_004[0xd8];
 CriticalSectionWrapper lock;
 unsigned char gap_0f8[0x5bc];
 ReplayInputSinkView *sink;
 unsigned char tag;
 unsigned char gap_6b9[3];
 unsigned sequence,metadata,unused_6c4;
 std::deque<unsigned short> values;
 void consume(ReplayInputPacketView *packet);
};
typedef char ConsumerSize[sizeof(ReplayConsumerView)==0x6dc?1:-1];
typedef char ConsumerLock[offsetof(ReplayConsumerView,lock)==0xdc?1:-1];
typedef char ConsumerSink[offsetof(ReplayConsumerView,sink)==0x6b4?1:-1];
void ReplayConsumerView::consume(ReplayInputPacketView *packet)
{
 if(packet->tag!=tag) {
  reject(3);
  return;
 }
 unsigned count=packet->sequence-sequence;
 metadata=packet->metadata;
 if(count<=packet->values.size()) {
  sequence=packet->sequence;
  while(count) {
   --count;
   lock.enter();
   unsigned short value=static_cast<unsigned short>(
    packet->values[count]);
   values.push_back(value);
   lock.leave();
   sink->append(value);
  }
 }
}
}
