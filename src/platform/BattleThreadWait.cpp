#include "platform/BattleThreadHandle.hpp"

namespace th105 {

extern "C" __declspec(dllimport) int __stdcall GetExitCodeThread(
    void *thread, unsigned long *exit_code);
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(
    void *thread, int priority);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *handle);

void BattleThreadHandle::wait_for_exit()
{
    if (handle_ != 0) {
        SetThreadPriority(handle_, 15);
        unsigned long exit_code = 259;
        while (exit_code == 259)
            GetExitCodeThread(handle_, &exit_code);
        CloseHandle(handle_);
        handle_ = 0;
    }
}

} // namespace th105
