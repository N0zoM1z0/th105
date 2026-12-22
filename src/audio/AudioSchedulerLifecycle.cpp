// The real global owner gives VC8 its constant-receiver lifecycle context.
#include <list>
extern template void std::list<void *>::_Tidy();

#include "audio/AudioSchedulerInitialization.cpp"
#ifndef TH105_BATTLE_THREAD_RUNTIME_ELSEWHERE
#define TH105_SEPARATE_BATTLE_THREAD_WAIT
#include "platform/BattleThreadHandleRuntime.cpp"
#undef TH105_SEPARATE_BATTLE_THREAD_WAIT
#endif
#ifndef TH105_CRITICAL_SECTION_RUNTIME_ELSEWHERE
#include "engine/CCriticalSection.cpp"
#endif

namespace th105 {

extern "C" __declspec(dllimport) int __stdcall SetEvent(void *event_handle);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *handle);

AudioSchedulerState::~AudioSchedulerState()
{
    running = 0;
    thread.wait_for_exit();
    EnterCriticalSection(
        &listener_lock.native);

    for (std::list<void *>::iterator it = listener_events.begin(),
         end = listener_events.end();
         it != end;
         ++it) {
        SetEvent(*it);
        CloseHandle(*it);
    }
    listener_events.clear();

    LeaveCriticalSection(
        &listener_lock.native);
}

AudioSchedulerState g_audio_scheduler_state;

} // namespace th105

#include "audio/AudioSchedulerThread.cpp"
