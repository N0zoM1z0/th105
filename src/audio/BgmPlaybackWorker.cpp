// JP1.06a 403B90: actual service, stream and token-queue call graph.
#define TH105_BGM_SEPARATE_BUFFER_VOLUME
#define TH105_BGM_START_LOCAL_OPTIMIZATION
#include "audio/BgmServiceLoad.cpp"
#undef TH105_BGM_START_LOCAL_OPTIMIZATION
#undef TH105_BGM_SEPARATE_BUFFER_VOLUME
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(
    void *, unsigned long);

namespace th105 {

extern BgmLoadServiceView g_bgm_playback_worker_service;
void run_bgm_playback_worker()
{
    while (g_bgm_playback_worker_service.running_18) {
        WaitForSingleObject(g_bgm_playback_worker_service.playback_event_10, 16);
        EnterCriticalSection(&g_bgm_playback_worker_service.lock_1c.critical_section_04);
        std::list<BgmHandleResult>::iterator current =
            g_bgm_playback_worker_service.active_88.begin();
        while (current != g_bgm_playback_worker_service.active_88.end()) {
            BgmStreamRuntime *stream =
                g_bgm_playback_worker_service.manager_38.lookup(current->value);
            if (stream && stream->update()) {
                g_bgm_playback_worker_service.retired_a0.push_back(*current);
                current = g_bgm_playback_worker_service.active_88.erase(current);
                SetEvent(g_bgm_playback_worker_service.loading_event_14);
            } else {
                ++current;
            }
        }
        LeaveCriticalSection(&g_bgm_playback_worker_service.lock_1c.critical_section_04);
    }
}

typedef char BgmWorkerPlaybackEvent[offsetof(BgmLoadServiceView, playback_event_10) == 0x10 ? 1 : -1];
typedef char BgmWorkerLoadingEvent[offsetof(BgmLoadServiceView, loading_event_14) == 0x14 ? 1 : -1];
typedef char BgmWorkerRunning[offsetof(BgmLoadServiceView, running_18) == 0x18 ? 1 : -1];
typedef char BgmWorkerLock[offsetof(BgmLoadServiceView, lock_1c) +
    offsetof(CriticalSectionWrapper, critical_section_04) == 0x20 ? 1 : -1];
typedef char BgmWorkerManager[offsetof(BgmLoadServiceView, manager_38) == 0x38 ? 1 : -1];
typedef char BgmWorkerActive[offsetof(BgmLoadServiceView, active_88) == 0x88 ? 1 : -1];
typedef char BgmWorkerRetired[offsetof(BgmLoadServiceView, retired_a0) == 0xa0 ? 1 : -1];

} // namespace th105
