#include "audio/IndexedSoundEvents.hpp"
#include "audio/WaveService.hpp"
#include "battle/BattleEvents.hpp"

namespace th105 {

unsigned g_indexed_event_handles[128];

void __cdecl dispatch_indexed_event(unsigned index)
{
    if (index <= 0x7f) {
        g_wave_service_lifetime.dispatch_wave_handle(g_indexed_event_handles[index]);
    }
}

} // namespace th105
