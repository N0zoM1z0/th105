#pragma once

#include <stddef.h>
// TryEnterCriticalSection is declared from Windows NT 4 on. Lean, so that
// Winsock 1 does not collide with the Winsock 2 of the network code.
#define _WIN32_WINNT 0x0500
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

namespace th105 {

// Polymorphic owner of one Win32 critical section.
struct CCriticalSection {
    CCriticalSection();
    virtual ~CCriticalSection();

    void enter();
    void leave();

    CRITICAL_SECTION native;
};

typedef char CheckCCriticalSectionSize[
    sizeof(CCriticalSection) == 0x1c ? 1 : -1];
typedef char CheckCCriticalSectionMemberOffset[
    offsetof(CCriticalSection, native) == 0x04 ? 1 : -1];

} // namespace th105
