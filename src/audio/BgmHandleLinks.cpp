#include "audio/BgmService.hpp"
#include "audio/BgmHandleLinks.hpp"
#include <windows.h>
#include <objbase.h>

namespace th105 {

void BgmService::link_handles(unsigned first, unsigned second)
{
    EnterCriticalSection(&lock.native);
    BgmStream *first_stream = manager.lookup(first);
    BgmStream *second_stream = manager.lookup(second);
    if (first_stream != 0 && second_stream != 0)
        first_stream->handoff(second_stream);
    LeaveCriticalSection(&lock.native);
}

extern "C" unsigned long __stdcall bgm_playback_thread(void *)
{
    if (CoInitialize(0) >= 0) {
        run_bgm_playback_worker();
        CoUninitialize();
    }
    return 0;
}

extern "C" unsigned long __stdcall bgm_loading_thread(void *)
{
    if (CoInitialize(0) >= 0) {
        run_bgm_loading_worker();
        CoUninitialize();
    }
    return 0;
}

} // namespace th105
