#include "AudioSchedulerRuntime.hpp"

// The removal path calls the checked SDK erase rather than inlining it.
template __declspec(noinline) std::list<void *>::iterator
std::list<void *>::erase(std::list<void *>::iterator);

namespace th105 {

extern "C" __declspec(dllimport) void *__stdcall CreateEventA(
    void *attributes,
    int manual_reset,
    int initial_state,
    const char *name);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *event_handle);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *handle);
extern "C" __declspec(dllimport) int __stdcall TryEnterCriticalSection(
    Win32CriticalSection24 *critical_section);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(
    void *handle,
    unsigned long milliseconds);

void *__cdecl create_audio_scheduler_listener_event()
{
    void *empty_handle = 0;
    EnterCriticalSection(&g_audio_scheduler_state.critical_section_00.critical_section_04);
    g_audio_scheduler_state.listeners_2c.push_back(empty_handle);
    g_audio_scheduler_state.listeners_2c.back() = CreateEventA(0, 0, 0, 0);
    LeaveCriticalSection(&g_audio_scheduler_state.critical_section_00.critical_section_04);
    return g_audio_scheduler_state.listeners_2c.back();
}

int __stdcall remove_audio_scheduler_listener_event(void *handle)
{
    int result = 0;
    EnterCriticalSection(&g_audio_scheduler_state.critical_section_00.critical_section_04);
    std::list<void *> &listeners = g_audio_scheduler_state.listeners_2c;
    struct ListenerSearch {
        std::list<void *>::iterator current, end;
    } search;
    search.current = listeners.begin();
    search.end = listeners.end();
    for (; search.current != search.end; ++search.current) {
        if (*search.current == handle) {
            SetEvent(*search.current);
            result = CloseHandle(*search.current);
            listeners.erase(search.current);
            break;
        }
    }
    LeaveCriticalSection(&g_audio_scheduler_state.critical_section_00.critical_section_04);
    return result;
}

int __stdcall wait_audio_scheduler_listener_event(void *handle)
{
    if (TryEnterCriticalSection(
            &g_audio_scheduler_state.critical_section_00.critical_section_04) > 0) {
        std::list<void *>::const_iterator it = g_audio_scheduler_state.listeners_2c.begin();
        std::list<void *>::const_iterator end = g_audio_scheduler_state.listeners_2c.end();
        for (; it != end; ++it) {
            if (*it == handle)
                break;
        }
        LeaveCriticalSection(&g_audio_scheduler_state.critical_section_00.critical_section_04);
        if (it != end)
            WaitForSingleObject(*it, 0xFFFFFFFFu);
    }
    return 0;
}

} // namespace th105
