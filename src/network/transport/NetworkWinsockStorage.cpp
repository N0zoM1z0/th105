#include "NetworkWinsockStorage.hpp"
#include <winsock2.h>

namespace th105 {

// The CRT initializes the lock at 0x006FA260; Winsock takes the +4 member.
extern "C" {
CriticalSectionWrapper g_winsock_runtime_lock;
WSADATA g_winsock_data;
unsigned int g_winsock_refcount;
}

typedef char WinsockDataExtent[sizeof(WSADATA) == 0x190 ? 1 : -1];

} // namespace th105
