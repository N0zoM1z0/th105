#include "BgmTransition.hpp"
#include "BgmService.hpp"
#include "audio/BgmTransition.hpp"

namespace th105 {

int g_bgm_handle;

void stop_bgm()
{
    g_bgm_service.stop(g_bgm_handle);
}

void fade_bgm(int duration_ms, int delay_ms)
{
    g_bgm_service.fade(g_bgm_handle, duration_ms, delay_ms, 1);
    g_bgm_handle = 0;
}

void set_bgm_volume(int duration_ms, int gain_percent)
{
    float gain = gain_percent / 100.0;
    g_bgm_service.set_level(g_bgm_handle, duration_ms, 0, gain);
}

} // namespace th105
