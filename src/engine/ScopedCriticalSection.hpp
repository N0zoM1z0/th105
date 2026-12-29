#pragma once

#include "engine/CCriticalSection.hpp"

namespace th105 {

// Holds a critical section for a scope with inline Win32 calls (ctor 0x00401850,
// dtor 0x00401870 out of line).
class ScopedCriticalSection {
public:
    explicit ScopedCriticalSection(CCriticalSection *lock) : lock_(lock)
    {
        EnterCriticalSection(&lock_->native);
    }
    explicit ScopedCriticalSection(CCriticalSection &lock);
    ~ScopedCriticalSection() { LeaveCriticalSection(&lock_->native); }

private:
    CCriticalSection *lock_;
};

} // namespace th105
