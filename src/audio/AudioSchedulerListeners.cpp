#include "AudioScheduler.hpp"
#include "audio/AudioSchedulerListeners.hpp"
#include <windows.h>

namespace th105 {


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
            WaitForSingleObject(*it, INFINITE);
    }
    return 0;
}

} // namespace th105
