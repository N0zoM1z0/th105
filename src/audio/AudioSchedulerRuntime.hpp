#pragma once

#include "platform/BattleThreadHandle.hpp"

#include "../engine/CriticalSectionWrapper.hpp"

#include <list>

namespace th105 {

struct ListenerHandles : std::list<void *> {
    // The listener removal edge passes the owner and returned iterator on the stack.
    iterator __stdcall erase_handle(iterator where);
};

struct AudioSchedulerState {
    AudioSchedulerState();
    ~AudioSchedulerState();

    CriticalSectionWrapper critical_section_00;
    BattleThreadHandle thread_1c;
    int tick_interval_24;
    int wait_adjustment_28;
    ListenerHandles listeners_2c;
    unsigned char running_38;
};

extern AudioSchedulerState g_audio_scheduler_state;

typedef char AudioSchedulerListenerLayout[
    sizeof(ListenerHandles) == 0xC &&
    offsetof(AudioSchedulerState, listeners_2c) == 0x2C ? 1 : -1];
typedef char AudioSchedulerStateSize[
    sizeof(AudioSchedulerState) == 0x3C ? 1 : -1];

} // namespace th105
