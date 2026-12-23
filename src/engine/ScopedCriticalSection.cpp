#include "engine/ScopedCriticalSection.hpp"

namespace th105 {

ScopedCriticalSection::ScopedCriticalSection(CCriticalSection &lock) : lock_(&lock)
{
    EnterCriticalSection(&lock.native);
}

} // namespace th105
