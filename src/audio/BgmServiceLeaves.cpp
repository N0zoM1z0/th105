#include "audio/BgmService.hpp"

extern "C" __declspec(dllimport) long __stdcall CoInitialize(void *);
extern "C" __declspec(dllimport) void __stdcall CoUninitialize();

namespace th105 {

void BgmLoadServiceView::link_handles(unsigned first, unsigned second)
{
    EnterCriticalSection(&lock_1c.critical_section_04);
    BgmStreamRuntime *first_stream = manager_38.lookup(first);
    BgmStreamRuntime *second_stream = manager_38.lookup(second);
    if (first_stream != 0 && second_stream != 0)
        first_stream->handoff(second_stream);
    LeaveCriticalSection(&lock_1c.critical_section_04);
}

extern "C" unsigned long __stdcall bgm_thread_one(void *)
{
    if (CoInitialize(0) >= 0) {
        run_bgm_playback_worker();
        CoUninitialize();
    }
    return 0;
}

extern "C" unsigned long __stdcall bgm_thread_two(void *)
{
    if (CoInitialize(0) >= 0) {
        run_bgm_loading_worker();
        CoUninitialize();
    }
    return 0;
}

} // namespace th105
