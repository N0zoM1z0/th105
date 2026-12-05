#define TH105_BGM_SEPARATE_BUFFER_VOLUME
#define TH105_BGM_PLAY_LOCAL_OPTIMIZATION
#include "audio/BgmServiceLoad.cpp"
#undef TH105_BGM_PLAY_LOCAL_OPTIMIZATION
#undef TH105_BGM_SEPARATE_BUFFER_VOLUME

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(
    void *, unsigned long);

namespace th105 {

OggStreamSource::~OggStreamSource() {}

BgmStreamRuntime::~BgmStreamRuntime()
{
    if (next_136c)
        next_136c->previous_1370 = 0;
    if (buffer_24.resource_04) {
        buffer_24.resource_04->release();
        buffer_24.resource_04 = 0;
    }
    if (source_30.stream_size) {
        if (source_30.reader)
            delete source_30.reader;
        source_30.reader = 0;
        ov_clear(&source_30.vorbis_file);
        source_30.stream_size = 0;
    }
}

void BgmLoadManagerView::release(unsigned handle)
{
    EnterCriticalSection(&lock_34.critical_section_04);
    __declspec(align(8)) ResourceHandleToken token;
    memcpy(&token, &handle, sizeof(token));
    unsigned short slot = token.slot_00;
    if (generations_14[slot] == token.generation_02) {
        generations_14[slot] = 0;
        streams_04.at(slot)->~BgmStreamRuntime();
        free_24.push_back(slot);
    }
    LeaveCriticalSection(&lock_34.critical_section_04);
}

extern BgmLoadServiceView g_bgm_loading_worker_service;

void run_bgm_loading_worker()
{
    std::list<BgmHandleResult> &retired = g_bgm_loading_worker_service.retired_a0;
    std::list<BgmHandleResult> &active = g_bgm_loading_worker_service.active_88;
    std::list<BgmHandleResult> &pending = g_bgm_loading_worker_service.pending_94;
    while (g_bgm_loading_worker_service.running_18) {
        WaitForSingleObject(g_bgm_loading_worker_service.loading_event_14, 0xffffffffUL);
        while (!pending.empty()) {
            WaitForSingleObject(g_bgm_loading_worker_service.loading_event_14, 1);
            BgmStreamRuntime *stream = g_bgm_loading_worker_service.manager_38.lookup(
                pending.front().value);
            if (stream) {
                if (stream->start()) {
                    EnterCriticalSection(&g_bgm_loading_worker_service.lock_1c.critical_section_04);
                    const BgmHandleResult &token = pending.front();
                    active.push_back(token);
                    LeaveCriticalSection(&g_bgm_loading_worker_service.lock_1c.critical_section_04);
                } else {
                    const BgmHandleResult &token = pending.front();
                    retired.push_back(token);
                }
            }
            pending.pop_front();
        }
        while (!retired.empty()) {
            WaitForSingleObject(g_bgm_loading_worker_service.loading_event_14, 1);
            g_bgm_loading_worker_service.manager_38.release(retired.front().value);
            retired.pop_front();
        }
    }
}

typedef char LoadingWorkerEvent[offsetof(BgmLoadServiceView, loading_event_14)==0x14?1:-1];
typedef char LoadingWorkerRunning[offsetof(BgmLoadServiceView, running_18)==0x18?1:-1];
typedef char LoadingWorkerLock[offsetof(BgmLoadServiceView, lock_1c) +
    offsetof(CriticalSectionWrapper, critical_section_04)==0x20?1:-1];
typedef char LoadingWorkerManager[offsetof(BgmLoadServiceView, manager_38)==0x38?1:-1];
typedef char LoadingWorkerPending[offsetof(BgmLoadServiceView, pending_94)==0x94?1:-1];
typedef char LoadingWorkerRetired[offsetof(BgmLoadServiceView, retired_a0)==0xa0?1:-1];

} // namespace th105
