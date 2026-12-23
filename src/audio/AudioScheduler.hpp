#pragma once

#include "platform/BattleThreadHandle.hpp"

#include "../engine/CCriticalSection.hpp"

#include <list>

namespace th105 {

struct ListenerHandles : std::list<void *> {
    // The listener removal edge passes the owner and returned iterator on the stack.
    iterator __stdcall erase_handle(iterator where);
};

struct AudioSchedulerState {
    AudioSchedulerState();
    ~AudioSchedulerState();

    CCriticalSection listener_lock;
    BattleThreadHandle thread;
    int tick_wait_ms;
    int next_wait_adjustment_ms;
    ListenerHandles listener_events;
    unsigned char running;
};

extern AudioSchedulerState g_audio_scheduler_state;

typedef char AudioSchedulerTimingOffsets[offsetof(AudioSchedulerState, tick_wait_ms) == 0x24 &&
                                                 offsetof(AudioSchedulerState,
                                                          next_wait_adjustment_ms) == 0x28
                                             ? 1
                                             : -1];
typedef char AudioSchedulerListenerLayout
    [sizeof(ListenerHandles) == 0xC && offsetof(AudioSchedulerState, listener_events) == 0x2C ? 1
                                                                                              : -1];
typedef char AudioSchedulerStateSize[sizeof(AudioSchedulerState) == 0x3C ? 1 : -1];

} // namespace th105
