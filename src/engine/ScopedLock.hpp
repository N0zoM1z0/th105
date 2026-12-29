#pragma once

#include "engine/CCriticalSection.hpp"

namespace th105 {

// Holds a lock for a scope through CCriticalSection::enter and leave.
class ScopedLock {
public:
    __forceinline explicit ScopedLock(CCriticalSection *lock) : lock_(lock) { lock_->enter(); }
    __forceinline ~ScopedLock() { lock_->leave(); }

private:
    CCriticalSection *lock_;
};

} // namespace th105
