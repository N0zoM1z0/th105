#include "audio/SystemSounds.hpp"
#include "audio/WaveService.hpp"
#include "battle/BattleEvents.hpp"

namespace th105 {

unsigned g_system_sound_handles[128];

void __cdecl play_system_sound(unsigned index)
{
    if (index <= 0x7f) {
        g_wave_service_lifetime.play_sound(g_system_sound_handles[index]);
    }
}

} // namespace th105
