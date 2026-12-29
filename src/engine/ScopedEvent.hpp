#pragma once

#include <windows.h>

namespace th105 {

// An auto-reset event waited on in 16 ms slices, closed at the end of the scope.
struct ScopedEventWait {
    HANDLE handle;
    unsigned wait_ms;

    ScopedEventWait() : handle(CreateEventA(0, FALSE, FALSE, 0)), wait_ms(16) {}
    ~ScopedEventWait() { CloseHandle(handle); }
    void wait() { WaitForSingleObject(handle, wait_ms); }
};

} // namespace th105
