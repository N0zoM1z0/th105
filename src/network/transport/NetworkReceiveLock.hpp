#pragma once

#include "engine/CCriticalSection.hpp"

namespace th105 {

class NetworkReceiveLock {
public:
    explicit NetworkReceiveLock(CCriticalSection *lock) : lock_(lock)
    { EnterCriticalSection(&lock_->native); }
    explicit NetworkReceiveLock(CCriticalSection &lock);
    ~NetworkReceiveLock()
    { LeaveCriticalSection(&lock_->native); }
private:
    CCriticalSection *lock_;
};

} // namespace th105
