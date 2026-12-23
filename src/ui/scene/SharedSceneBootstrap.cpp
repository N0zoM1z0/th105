#define WIN32_LEAN_AND_MEAN
#include "battle/BattleObjectManager.hpp"
#include "battle/effects/WeatherScenery.hpp"
#include "battle/fighter/FighterRoster.hpp"
#include "battle/SharedBattle.hpp"
#include "battle/info/InfoManagerResources.hpp"

#include <string.h>
#include <utility>
#include "assets/CaseInsensitivePathHash.hpp"
#include "ui/scene/SharedSceneBootstrap.hpp"

namespace th105 {

void __cdecl initialize_shared_battle_runtime()
{
    g_fighter_roster = new FighterRoster;
    g_battle_object_manager = new BattleObjectManager;
    g_weather_scenery = new WeatherScenery;
    g_battle_effect_pool = new CEffectManager<EffectObject>;
    g_practice_settings = new PracticeSettings;

    g_battle_effect_pool->load_effect_resource_and_preallocate("data/effect/effect.pat", 256);
    g_weather_scenery->load_scenery();

    char path[260];
    for (int track = 0; track < BgmBannerTrackCount; ++track) {
        wsprintfA(path, "data/bgm/st%02d.ogg", track);
        const unsigned path_key =
            case_insensitive_crc32(reinterpret_cast<const unsigned char *>(path), strlen(path));
        g_bgm_banner_actions.insert(
            std::make_pair(path_key, static_cast<unsigned short>(track + FirstBgmBannerAction)));
    }
}

} // namespace th105
