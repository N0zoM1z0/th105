#include "platform/BattleThreadHandle.hpp"

namespace th105 {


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

#include <windows.h>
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
        return exit_code == STILL_ACTIVE;
    }
    return false;
}

} // namespace th105
