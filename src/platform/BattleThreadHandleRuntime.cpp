#include "platform/BattleThreadHandle.hpp"
#include "platform/Win32Constants.hpp"

namespace th105 {

extern "C" __declspec(dllimport) int __stdcall GetExitCodeThread(
    void *thread, unsigned long *exit_code);
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(
    void *thread, int priority);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *handle);

BattleThreadHandle::BattleThreadHandle()
    : handle_(0)
{
}

BattleThreadHandle::~BattleThreadHandle()
{
    wait_for_exit();
}

} // namespace th105

#include "platform/BattleThreadStart.cpp"

#ifndef TH105_SEPARATE_BATTLE_THREAD_WAIT
#include "platform/BattleThreadWait.cpp"
#endif

namespace th105 {

int BattleThreadHandle::set_priority(int priority)
{
    return SetThreadPriority(handle_, priority);
}

bool BattleThreadHandle::is_running()
{
    if (handle_ != 0) {
        unsigned long exit_code;
        GetExitCodeThread(handle_, &exit_code);
        return exit_code == th105::Win32StillActive;
    }
    return false;
}

} // namespace th105
