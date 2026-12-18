#include "AudioSchedulerRuntime.hpp"

namespace th105 {

extern "C" __declspec(dllimport) unsigned __stdcall timeBeginPeriod(unsigned);
unsigned long __stdcall AudioScheduler_thread_main(void *);

AudioSchedulerState::AudioSchedulerState()
{
    tick_interval = 16;
    wait_adjustment = 0;
    running = 1;
    timeBeginPeriod(1);
    listeners_2c.clear();
    thread.start(AudioScheduler_thread_main, 0);
    thread.set_priority(15);
}

} // namespace th105
