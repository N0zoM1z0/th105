#include "platform/BattleThreadHandle.hpp"

namespace th105 {

extern "C" __declspec(dllimport) void *__stdcall CreateThread(
    void *attributes, unsigned long stack_size,
    unsigned long (__stdcall *start)(void *), void *parameter,
    unsigned long creation_flags, unsigned long *thread_id);

bool BattleThreadHandle::start(
    unsigned long (__stdcall *entry)(void *), void *parameter)
{
    wait_for_exit();
    handle_ = CreateThread(0, 0, entry, parameter, 0, &thread_id_);
    return handle_ != 0;
}

} // namespace th105
