#include "battle/GameMode.hpp"
#include "battle/BattleManagerArcade.hpp"
#include "battle/BattlePhaseBlock.hpp"
#include "battle/InfoManager.hpp"

namespace th105 {

struct BattleManagerBaseStoryDependency {
    virtual ~BattleManagerBaseStoryDependency();
    unsigned char storage_004[0x70];
    BattleManagerBaseStoryDependency();
};

struct StorySceneManagerBootstrap : BattleManagerBaseStoryDependency {
    unsigned char storage_074[0x34];
    StorySceneManagerBootstrap();
};

StorySceneManagerBootstrap::StorySceneManagerBootstrap()
{
}

extern StorySceneManagerBootstrap *g_story_scene_renderer;

void __cdecl initialize_story_managers();

void __cdecl initialize_normal_scene_managers()
{
    g_scene_renderer = new CBattleManager;
    g_info_manager = reinterpret_cast<InfoManager *>(new CInfoManagerNormal);
}

void __cdecl initialize_arcade_scene_managers()
{
    g_scene_renderer = new CBattleManagerArcade;
    g_info_manager = reinterpret_cast<InfoManager *>(new CInfoManagerNormal);
}

void __cdecl initialize_story_scene_managers()
{
    g_story_scene_renderer = new StorySceneManagerBootstrap;
    g_info_manager = reinterpret_cast<InfoManager *>(new CInfoManagerStory);
    g_battle_phase_block = new BattlePhaseBlock;
}

void __cdecl destroy_scene_managers()
{
    if (g_scene_renderer) {
        delete g_scene_renderer;
        g_scene_renderer = 0;
    }
    if (g_info_manager) {
        delete reinterpret_cast<CInfoManagerBase *>(g_info_manager);
        g_info_manager = 0;
    }
    if (g_battle_phase_block) {
        delete g_battle_phase_block;
        g_battle_phase_block = 0;
    }
}

void __cdecl prepare_scene_resources_by_mode()
{
    destroy_scene_managers();
    switch (g_game_mode) {
    case static_cast<GameMode>(0):
        initialize_story_scene_managers();
        break;
    case GAME_MODE_VS_COM:
        initialize_arcade_scene_managers();
        break;
    case static_cast<GameMode>(7):
        initialize_story_managers();
        break;
    default:
        initialize_normal_scene_managers();
        break;
    }
}

} // namespace th105
