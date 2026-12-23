#include "ConfigAudioHelpers.hpp"
#include "audio/BgmService.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "audio/WaveService.hpp"
#include "ui/menu/ConfigAudioHelpers.hpp"

namespace th105 {

// The menu's 100% setting supplies 0.75 to either master gain setter.
void apply_bgm_percent(int value)
{
    const float scaled = value * 0.01f * 0.75;
    g_bgm_service.set_master_gain(scaled);
}

void apply_se_percent(int value)
{
    const float scaled = value * 0.01f * 0.75;
    g_wave_service_lifetime.set_master_gain(scaled);
    for (int index = 0; index < 128; ++index)
        g_wave_service_lifetime.set_handle_gain(g_indexed_event_handles[index], 1.0f);
}

} // namespace th105
