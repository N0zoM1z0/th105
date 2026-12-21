#include "battle/info/InfoManager.hpp"
#include "audio/BgmPlayback.hpp"

namespace th105 {

InfoEffectObject *CInfoManagerBase::publish_transition_effect(int effect_id)
{
    return hud_effects.spawn_effect(effect_id, 320.0f, 240.0f, 1, 0, 0);
}

void CInfoManagerBase::show_bgm_banner(float y)
{
    unsigned int path_key = current_bgm_path_key();
    BgmBannerActionMap::iterator banner = g_bgm_banner_actions.find(path_key);
    if (banner != g_bgm_banner_actions.end()) {
        hud_effects.spawn_effect(
            banner->second,
            2000.0f, y, 1, 0, 0);
    }
}

} // namespace th105
