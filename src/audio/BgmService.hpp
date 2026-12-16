#pragma once

#include "audio/BgmHandleResult.hpp"
#include "audio/BgmStreamRuntime.hpp"
#include "engine/CriticalSectionWrapper.hpp"
#include "platform/BattleThreadHandle.hpp"
#include <list>
#include <stddef.h>
#include <vector>

namespace th105 {

struct BgmLoadManagerView {
    BgmLoadManagerView();
    virtual ~BgmLoadManagerView();

    std::vector<BgmStreamRuntime *> streams_04;
    std::vector<unsigned> generations_14;
    std::list<unsigned> free_24;
    unsigned generation_30;
    CriticalSectionWrapper lock_34;

    BgmStreamRuntime *acquire(BgmHandleResult &result);
    BgmStreamRuntime *lookup(unsigned handle);
    void release(unsigned handle);
};

// Single 0xb4-byte owner at 0x007026E0. The two workers, token allocator
// and scene manager all use these events, queues and the same stream lock.
struct BgmLoadServiceView {
    BgmLoadServiceView();
    void initialize();
    void shutdown();
    BgmHandleResult allocate_handle();
    bool play(BgmHandleResult handle, const char *path, bool queued, float gain);
    void schedule_or_start(unsigned handle, int delay);
    void stop(unsigned handle);
    void fade(unsigned handle, int duration, int delay, int retire);
    void set_level(unsigned handle, int duration, int delay, float gain);
    void link_handles(unsigned first, unsigned second);
    void set_master_gain(float gain);

    BattleThreadHandle workers_00[2];
    void *playback_event_10;
    void *loading_event_14;
    bool running_18;
    CriticalSectionWrapper lock_1c;
    BgmLoadManagerView manager_38;
    std::list<BgmHandleResult> active_88, pending_94, retired_a0;
    float gain_ac, gain_b0;
};

extern BgmLoadServiceView g_bgm_service;
extern const float bgm_minimum_gain;

void run_bgm_playback_worker();
void run_bgm_loading_worker();

typedef char BgmManagerExtent[sizeof(BgmLoadManagerView) == 0x50 ? 1 : -1];
typedef char BgmServiceExtent[sizeof(BgmLoadServiceView) == 0xb4 ? 1 : -1];
typedef char BgmLockOffset[offsetof(BgmLoadServiceView, lock_1c) == 0x1c ? 1 : -1];
typedef char BgmManagerOffset[offsetof(BgmLoadServiceView, manager_38) == 0x38 ? 1 : -1];
typedef char BgmActiveOffset[offsetof(BgmLoadServiceView, active_88) == 0x88 ? 1 : -1];
typedef char BgmGainOffset[offsetof(BgmLoadServiceView, gain_ac) == 0xac ? 1 : -1];

} // namespace th105
