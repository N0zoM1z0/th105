#pragma once

#include "audio/BgmHandleResult.hpp"
#include "audio/BgmStreamRuntime.hpp"
#include "engine/CriticalSectionWrapper.hpp"
#include "platform/BattleThreadHandle.hpp"
#include <list>
#include <stddef.h>
#include <vector>

namespace th105 {

struct BgmStreamManager {
    BgmStreamManager();
    virtual ~BgmStreamManager();

    std::vector<BgmStreamRuntime *> streams;
    std::vector<unsigned> generations;
    std::list<unsigned> free;
    unsigned generation_30;
    CriticalSectionWrapper lock_34;

    BgmStreamRuntime *acquire(BgmHandleResult &result);
    BgmStreamRuntime *lookup(unsigned handle);
    void release(unsigned handle);
};

// Single 0xb4-byte owner at 0x007026E0. The two workers, token allocator
// and scene manager all use these events, queues and the same stream lock.
struct BgmService {
    BgmService();
    ~BgmService();
    void initialize();
    void shutdown();
    BgmHandleResult allocate_handle();
    bool play(BgmHandleResult handle, const char *path, bool queued, float gain);
    void schedule_or_start(unsigned handle, int delay_ms);
    void stop(unsigned handle);
    void fade(unsigned handle, int duration_ms, int delay_ms, int retire_after_fade);
    void set_level(unsigned handle, int duration_ms, int delay_ms, float gain);
    void link_handles(unsigned first, unsigned second);
    void set_master_gain(float gain);

    BattleThreadHandle playback_thread;
    BattleThreadHandle loading_thread;
    void *playback_event;
    void *loading_event;
    bool running;
    CriticalSectionWrapper lock;
    BgmStreamManager manager;
    std::list<BgmHandleResult> active_handles;
    std::list<BgmHandleResult> pending_load_handles;
    std::list<BgmHandleResult> retired_handles;
    float master_gain;
    float master_gain_scale;
};

extern BgmService g_bgm_service;
extern const float bgm_minimum_gain;

void run_bgm_playback_worker();
void run_bgm_loading_worker();

typedef char BgmManagerExtent[sizeof(BgmStreamManager) == 0x50 ? 1 : -1];
typedef char BgmManagerGenerationOffset[offsetof(BgmStreamManager, generation_30) == 0x30 ? 1 : -1];
typedef char BgmManagerLockOffset[offsetof(BgmStreamManager, lock_34) == 0x34 ? 1 : -1];
typedef char BgmServiceExtent[sizeof(BgmService) == 0xb4 ? 1 : -1];
typedef char BgmPlaybackThreadOffset[offsetof(BgmService, playback_thread) == 0x00 ? 1 : -1];
typedef char BgmLoadingThreadOffset[offsetof(BgmService, loading_thread) == 0x08 ? 1 : -1];
typedef char BgmLockOffset[offsetof(BgmService, lock) == 0x1c ? 1 : -1];
typedef char BgmManagerOffset[offsetof(BgmService, manager) == 0x38 ? 1 : -1];
typedef char BgmServiceQueuesAndGain[
    offsetof(BgmService, active_handles) == 0x88 &&
    offsetof(BgmService, pending_load_handles) == 0x94 &&
    offsetof(BgmService, retired_handles) == 0xa0 &&
    offsetof(BgmService, master_gain) == 0xac &&
    offsetof(BgmService, master_gain_scale) == 0xb0 ? 1 : -1];

} // namespace th105
