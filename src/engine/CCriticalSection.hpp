#pragma once

#include <stddef.h>

namespace th105 {

// Win32 x86 RTL_CRITICAL_SECTION layout used by the target's imported
// EnterCriticalSection/LeaveCriticalSection calls.
struct Win32CriticalSection {
    void *debug_info;
    long lock_count;
    long recursion_count;
    void *owning_thread;
    void *lock_semaphore;
    unsigned spin_count;
};

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(
    Win32CriticalSection *critical_section);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(
    Win32CriticalSection *critical_section);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(
    Win32CriticalSection *critical_section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(
    Win32CriticalSection *critical_section);

// Polymorphic owner of one Win32 critical section.
struct CCriticalSection {
    CCriticalSection();
    virtual ~CCriticalSection();

    void enter();
    void leave();

    Win32CriticalSection native;
};

typedef char CheckCCriticalSectionSize[
    sizeof(CCriticalSection) == 0x1c ? 1 : -1];
typedef char CheckWin32CriticalSectionSize[
    sizeof(Win32CriticalSection) == 0x18 ? 1 : -1];
typedef char CheckCCriticalSectionMemberOffset[
    offsetof(CCriticalSection, native) == 0x04 ? 1 : -1];

} // namespace th105
