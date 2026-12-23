#include "audio/BgmService.hpp"
#include "audio/BgmServiceLeaves.hpp"

extern "C" __declspec(dllimport) long __stdcall CoInitialize(void *);
extern "C" __declspec(dllimport) void __stdcall CoUninitialize();

namespace th105 {

void BgmService::link_handles(unsigned first, unsigned second)
{
    EnterCriticalSection(&lock.native);
    BgmStreamRuntime *first_stream = manager.lookup(first);
    BgmStreamRuntime *second_stream = manager.lookup(second);
    if (first_stream != 0 && second_stream != 0)
        first_stream->handoff(second_stream);
    LeaveCriticalSection(&lock.native);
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
