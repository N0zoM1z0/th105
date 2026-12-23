#include "platform/Win32Constants.hpp"
#include "audio/BgmLoadingWorker.hpp"
#ifdef TH105_WAVE_MERGED
#include "audio/BgmService.hpp"
#include "assets/ResourceHandleManager.hpp"
#include <string.h>
#else
#define TH105_BGM_SEPARATE_BUFFER_VOLUME
#define TH105_BGM_PLAY_LOCAL_OPTIMIZATION
#include "audio/BgmServiceLoad.cpp"
#undef TH105_BGM_PLAY_LOCAL_OPTIMIZATION
#undef TH105_BGM_SEPARATE_BUFFER_VOLUME
#include "audio/BgmStreamRelease.cpp"
#endif
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(
    void *, unsigned long);

namespace th105 {

void run_bgm_loading_worker()
{
    std::list<BgmHandleResult> &retired = g_bgm_service.retired_handles;
    std::list<BgmHandleResult> &active = g_bgm_service.active_handles;
    std::list<BgmHandleResult> &pending = g_bgm_service.pending_load_handles;
    while (g_bgm_service.running) {
        WaitForSingleObject(g_bgm_service.loading_event, Win32Infinite);
        while (!pending.empty()) {
            WaitForSingleObject(g_bgm_service.loading_event, 1);
            BgmStreamRuntime *stream = g_bgm_service.manager.lookup(
                pending.front().value);
            if (stream) {
                if (stream->start()) {
                    EnterCriticalSection(&g_bgm_service.lock.native);
                    const BgmHandleResult &token = pending.front();
                    active.push_back(token);
                    LeaveCriticalSection(&g_bgm_service.lock.native);
                } else {
                    const BgmHandleResult &token = pending.front();
                    retired.push_back(token);
                }
            }
            pending.pop_front();
        }
        while (!retired.empty()) {
            WaitForSingleObject(g_bgm_service.loading_event, 1);
            g_bgm_service.manager.release(retired.front().value);
            retired.pop_front();
        }
    }
}

typedef char LoadingWorkerEvent[offsetof(BgmService, loading_event)==0x14?1:-1];
typedef char LoadingWorkerRunning[offsetof(BgmService, running)==0x18?1:-1];
typedef char LoadingWorkerLock[offsetof(BgmService, lock) +
    offsetof(CCriticalSection, native)==0x20?1:-1];
typedef char LoadingWorkerManager[offsetof(BgmService, manager)==0x38?1:-1];
typedef char LoadingWorkerPending[offsetof(BgmService, pending_load_handles)==0x94?1:-1];
typedef char LoadingWorkerRetired[offsetof(BgmService, retired_handles)==0xa0?1:-1];

} // namespace th105
