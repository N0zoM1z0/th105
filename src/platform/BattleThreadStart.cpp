#include "platform/BattleThreadHandle.hpp"
#include <windows.h>

namespace th105 {


bool BattleThreadHandle::start(
    unsigned long (__stdcall *entry)(void *), void *parameter)
{
    wait_for_exit();
    handle_ = CreateThread(0, 0, entry, parameter, 0, &thread_id_);
    return handle_ != 0;
}

} // namespace th105
