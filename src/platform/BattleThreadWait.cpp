#include "platform/BattleThreadHandle.hpp"
#include "platform/Win32Constants.hpp"

namespace th105 {

extern "C" __declspec(dllimport) int __stdcall GetExitCodeThread(
    void *thread, unsigned long *exit_code);
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(
    void *thread, int priority);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *handle);

void BattleThreadHandle::wait_for_exit()
{
    if (handle_ != 0) {
        SetThreadPriority(handle_, Win32ThreadPriorityTimeCritical);
        unsigned long exit_code = th105::Win32StillActive;
        while (exit_code == th105::Win32StillActive)
            GetExitCodeThread(handle_, &exit_code);
        CloseHandle(handle_);
        handle_ = 0;
    }
}

} // namespace th105
