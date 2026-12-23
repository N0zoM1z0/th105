#include "platform/BattleThreadHandle.hpp"
#include <windows.h>

namespace th105 {


void BattleThreadHandle::wait_for_exit()
{
    if (handle_ != 0) {
        SetThreadPriority(handle_, THREAD_PRIORITY_TIME_CRITICAL);
        unsigned long exit_code = STILL_ACTIVE;
        while (exit_code == STILL_ACTIVE)
            GetExitCodeThread(handle_, &exit_code);
        CloseHandle(handle_);
        handle_ = 0;
    }
}

} // namespace th105
