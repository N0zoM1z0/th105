#include "network/transport/NetworkReceiveLock.hpp"

namespace th105 {

NetworkReceiveLock::NetworkReceiveLock(CCriticalSection &lock) : lock_(&lock)
{
    EnterCriticalSection(&lock.native);
}

} // namespace th105
