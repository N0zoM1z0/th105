#ifdef TH105_WAVE_MERGED
#include "audio/BgmService.hpp"
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
#else
// JP1.06a 403B90: actual service, stream and token-queue call graph.
#define TH105_BGM_SEPARATE_BUFFER_VOLUME
#define TH105_BGM_START_LOCAL_OPTIMIZATION
#include "audio/BgmServiceLoad.cpp"
#undef TH105_BGM_START_LOCAL_OPTIMIZATION
#undef TH105_BGM_SEPARATE_BUFFER_VOLUME
#endif
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(
    void *, unsigned long);

namespace th105 {

void run_bgm_playback_worker()
{
    while (g_bgm_service.running) {
        WaitForSingleObject(g_bgm_service.playback_event, 16);
        EnterCriticalSection(&g_bgm_service.lock.critical_section_04);
        std::list<BgmHandleResult>::iterator current =
            g_bgm_service.active_handles.begin();
        while (current != g_bgm_service.active_handles.end()) {
            BgmStreamRuntime *stream =
                g_bgm_service.manager.lookup(current->value);
            if (stream && stream->update()) {
                g_bgm_service.retired_handles.push_back(*current);
                current = g_bgm_service.active_handles.erase(current);
                SetEvent(g_bgm_service.loading_event);
            } else {
                ++current;
            }
        }
        LeaveCriticalSection(&g_bgm_service.lock.critical_section_04);
    }
}

typedef char BgmWorkerPlaybackEvent[offsetof(BgmService, playback_event) == 0x10 ? 1 : -1];
typedef char BgmWorkerLoadingEvent[offsetof(BgmService, loading_event) == 0x14 ? 1 : -1];
typedef char BgmWorkerRunning[offsetof(BgmService, running) == 0x18 ? 1 : -1];
typedef char BgmWorkerLock[offsetof(BgmService, lock) +
    offsetof(CriticalSectionWrapper, critical_section_04) == 0x20 ? 1 : -1];
typedef char BgmWorkerManager[offsetof(BgmService, manager) == 0x38 ? 1 : -1];
typedef char BgmWorkerActive[offsetof(BgmService, active_handles) == 0x88 ? 1 : -1];
typedef char BgmWorkerRetired[offsetof(BgmService, retired_handles) == 0xa0 ? 1 : -1];

} // namespace th105
