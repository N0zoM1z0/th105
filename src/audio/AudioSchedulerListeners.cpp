#include "AudioSchedulerRuntime.hpp"
#include "platform/Win32Constants.hpp"
#include "audio/AudioSchedulerListeners.hpp"

namespace th105 {

extern "C" __declspec(dllimport) void *__stdcall CreateEventA(
    void *attributes,
    int manual_reset,
    int initial_state,
    const char *name);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *event_handle);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *handle);
extern "C" __declspec(dllimport) int __stdcall TryEnterCriticalSection(
    Win32CriticalSection *critical_section);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(
    void *handle,
    unsigned long milliseconds);

void *__cdecl create_audio_scheduler_listener_event()
{
    void *empty_handle = 0;
    EnterCriticalSection(&g_audio_scheduler_state.listener_lock.native);
    g_audio_scheduler_state.listener_events.push_back(empty_handle);
    g_audio_scheduler_state.listener_events.back() = CreateEventA(0, 0, 0, 0);
    LeaveCriticalSection(&g_audio_scheduler_state.listener_lock.native);
    return g_audio_scheduler_state.listener_events.back();
}

// Removal closes the Win32 event and erases a node of plain handles.
__declspec(nothrow) int __stdcall remove_audio_scheduler_listener_event(void *handle)
{
    int result = 0;
    EnterCriticalSection(&g_audio_scheduler_state.listener_lock.native);
    ListenerHandles &listeners = g_audio_scheduler_state.listener_events;
    struct ListenerSearch {
        std::list<void *>::iterator current, end;
    } search;
    search.current = listeners.begin();
    search.end = listeners.end();
    for (; search.current != search.end; ++search.current) {
        if (*search.current == handle) {
            SetEvent(*search.current);
            result = CloseHandle(*search.current);
            listeners.erase_handle(search.current);
            break;
        }
    }
    LeaveCriticalSection(&g_audio_scheduler_state.listener_lock.native);
    return result;
}

int __stdcall wait_audio_scheduler_listener_event(void *handle)
{
    if (TryEnterCriticalSection(
            &g_audio_scheduler_state.listener_lock.native) > 0) {
        std::list<void *>::const_iterator it = g_audio_scheduler_state.listener_events.begin();
        std::list<void *>::const_iterator end = g_audio_scheduler_state.listener_events.end();
        for (; it != end; ++it) {
            if (*it == handle)
                break;
        }
        LeaveCriticalSection(&g_audio_scheduler_state.listener_lock.native);
        if (it != end)
            WaitForSingleObject(*it, Win32Infinite);
    }
    return 0;
}

} // namespace th105
