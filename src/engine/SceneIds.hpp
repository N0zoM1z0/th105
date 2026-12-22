#pragma once

namespace th105 {

// The ids CSceneManager::create_scene builds and IScene::update returns.
// Returning the current id keeps the scene; no scene is built for 4 or 7.
enum SceneId {
    SceneExit = -1,
    SceneLogo = 0,
    SceneOpening = 1,
    SceneTitle = 2,
    SceneSelect = 3,
    SceneBattle = 5,
    SceneLoading = 6,
    SceneSelectSV = 8,
    SceneSelectCL = 9,
    SceneLoadingSV = 10,
    SceneLoadingCL = 11,
    SceneLoadingWatch = 12,
    SceneBattleSV = 13,
    SceneBattleCL = 14,
    SceneBattleWatch = 15,
    SceneSelectScenario = 16,
    SceneEnding = 20,
    // g_scene_mode while no menu has asked for a scene.
    SceneNoRequest = 22,
};

} // namespace th105
