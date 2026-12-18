#include "network/transport/NetworkReceiveLock.hpp"

namespace th105 {

NetworkReceiveLock::NetworkReceiveLock(CriticalSectionWrapper &lock) : lock_(&lock)
{
    EnterCriticalSection(&lock.critical_section_04);
}

} // namespace th105
