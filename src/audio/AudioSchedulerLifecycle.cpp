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
#include "engine/CriticalSectionWrapper.cpp"
#endif

namespace th105 {

extern "C" __declspec(dllimport) int __stdcall SetEvent(void *event_handle);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *handle);

AudioSchedulerState::~AudioSchedulerState()
{
    running_38 = 0;
    thread_1c.wait_for_exit();
    EnterCriticalSection(
        &critical_section_00.critical_section_04);

    for (std::list<void *>::iterator it = listeners_2c.begin(),
         end = listeners_2c.end();
         it != end;
         ++it) {
        SetEvent(*it);
        CloseHandle(*it);
    }
    listeners_2c.clear();

    LeaveCriticalSection(
        &critical_section_00.critical_section_04);
}

AudioSchedulerState g_audio_scheduler_state;

} // namespace th105

#include "audio/AudioSchedulerThread.cpp"
