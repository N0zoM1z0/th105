#include "ConfigAudioHelpers.hpp"
#include "audio/BgmService.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "audio/WaveService.hpp"

namespace th105 {

// The menu's 100% setting supplies 0.75 to either master gain setter.
void apply_bgm_percent(int value)
{
    const float scaled = static_cast<float>(
        static_cast<double>(value) * 0.01f * 0.75);
    g_bgm_service.set_master_gain(scaled);
}

void apply_se_percent(int value)
{
    const float scaled = static_cast<float>(
        static_cast<double>(value) * 0.01f * 0.75);
    g_wave_service_lifetime.set_master_gain(scaled);
    unsigned *current = g_indexed_event_handles;
    do {
        g_wave_service_lifetime.set_handle_gain(*current, 1.0f);
        ++current;
    } while (reinterpret_cast<int>(current) <
             reinterpret_cast<int>(g_indexed_event_handles + 128));
}

} // namespace th105
