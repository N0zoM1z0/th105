#include "audio/BgmService.hpp"
namespace th105 {
extern "C" __declspec(dllimport) void *__stdcall CreateEventA(void *,int,int,const char *);
extern "C" __declspec(dllimport) void *__stdcall CreateThread(void *,unsigned long,
    unsigned long (__stdcall *)(void *),void *,unsigned long,unsigned long *);
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void *,int);
extern "C" unsigned long __stdcall bgm_thread_one(void *);
extern "C" unsigned long __stdcall bgm_thread_two(void *);

// These are the same observed thread methods as BattleThreadHandleRuntime.cpp.
// Keeping their bodies visible models the native inlined starts, not a new ABI.
#ifndef TH105_BATTLE_THREAD_RUNTIME_ELSEWHERE
bool BattleThreadHandle::start(unsigned long (__stdcall *entry)(void *),void *parameter)
{
    wait_for_exit();
    handle_ = CreateThread(0,0,entry,parameter,0,&thread_id_);
    return handle_ != 0;
}
int BattleThreadHandle::set_priority(int priority)
{
    return SetThreadPriority(handle_,priority);
}
#endif

void BgmService::initialize()
{
    running = true;
    playback_event = CreateEventA(0,0,0,0);
    loading_event = CreateEventA(0,0,0,0);
    playback_thread.start(bgm_thread_one,0);
    playback_thread.set_priority(15);
    loading_thread.start(bgm_thread_two,0);
    master_gain = master_gain_scale = 1.0f;
}
}
