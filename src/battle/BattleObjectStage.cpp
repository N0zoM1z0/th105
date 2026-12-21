#include "battle/BattleObjectManagerRuntime.hpp"

namespace th105 {

extern unsigned char g_battle_stage;

void BattleObjectManager::publish_stage(int stage, int fade_ticks, bool allow_queue)
{
    g_battle_stage = static_cast<unsigned char>(stage);
    float fade_in_delta = fade_ticks ? 1.0f / static_cast<float>(fade_ticks) : 0.0f;

    if (allow_queue && !active_backgrounds.empty() && fade_ticks > 0) {
        BattleRenderRequest request = {static_cast<unsigned>(stage), fade_in_delta};
        background_load_requests.push_back(request);
        SetEvent(background_load_event);
        return;
    }

    dispatch_request(static_cast<unsigned>(stage), fade_in_delta);
}

} // namespace th105
