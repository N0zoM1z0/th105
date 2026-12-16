#include "BgmTransition.hpp"
#include "BgmService.hpp"

namespace th105 {

int g_bgm_handle;

void stop_bgm()
{
    g_bgm_service.stop(g_bgm_handle);
}

void fade_bgm(int duration, int target)
{
    g_bgm_service.fade(g_bgm_handle, duration, target, 1);
    g_bgm_handle = 0;
}

void set_bgm_volume(int first, int percent)
{
    float value = static_cast<float>(percent / 100.0);
    g_bgm_service.set_level(g_bgm_handle, first, 0, value);
}

} // namespace th105
