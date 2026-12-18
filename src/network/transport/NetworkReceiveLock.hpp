#pragma once

#include "engine/CriticalSectionWrapper.hpp"

namespace th105 {

class NetworkReceiveLock {
public:
    explicit NetworkReceiveLock(CriticalSectionWrapper *lock) : lock_(lock)
    { EnterCriticalSection(&lock_->critical_section_04); }
    explicit NetworkReceiveLock(CriticalSectionWrapper &lock);
    ~NetworkReceiveLock()
    { LeaveCriticalSection(&lock_->critical_section_04); }
private:
    CriticalSectionWrapper *lock_;
};

} // namespace th105
