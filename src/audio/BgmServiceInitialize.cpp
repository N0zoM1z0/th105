#include "audio/BgmService.hpp"
#include "audio/BgmHandleLinks.hpp"
#include <windows.h>
namespace th105 {

// These thread methods are the ones of BattleThreadHandle, inlined here.
#ifndef TH105_BATTLE_THREAD_RUNTIME_ELSEWHERE
bool BattleThreadHandle::start(unsigned long(__stdcall *entry)(void *), void *parameter)
{
    wait_for_exit();
    handle_ = CreateThread(0, 0, entry, parameter, 0, &thread_id_);
    return handle_ != 0;
}
int BattleThreadHandle::set_priority(int priority)
{
    return SetThreadPriority(handle_, priority);
}
#endif

void BgmService::initialize()
{
    running = true;
    playback_event = CreateEventA(0, 0, 0, 0);
    loading_event = CreateEventA(0, 0, 0, 0);
    playback_thread.start(bgm_playback_thread, 0);
    playback_thread.set_priority(15);
    loading_thread.start(bgm_loading_thread, 0);
    master_gain = master_gain_scale = 1.0f;
}
}
