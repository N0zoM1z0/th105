#pragma once

#include "platform/BattleThreadHandle.hpp"
#include "engine/TextureHandleValue.hpp"

#include "battle/BattleRenderHelpers.hpp"
#include "battle/BattleBaseEffectLifetime.hpp"

#include <list>
#include <windows.h>
#include <stddef.h>

namespace th105 {

struct BattleRenderRequest {
    unsigned background_id;
    float fade_in_delta;
};
typedef char BattleRenderRequest_layout[
    sizeof(BattleRenderRequest) == 0x08 &&
    offsetof(BattleRenderRequest, fade_in_delta) == 0x04 ? 1 : -1];

struct BattleRenderVertex36 {
    float screen_x;
    float screen_y;
    float z_08;
    float reciprocal_w;
    unsigned color_10;
    float x_14;
    float y_18;
    float u_1c;
    float v_20;
};
typedef char BattleRenderVertex36_size[sizeof(BattleRenderVertex36) == 0x24 ? 1 : -1];
typedef char BattleRenderVertex36_color_offset[offsetof(BattleRenderVertex36, color_10) == 0x10 ? 1 : -1];

struct BattleObjectManager {
    std::list<BattleRenderRequest> render_requests;
    unsigned char running;
    unsigned char reserved_0d[3];
    BattleThreadHandle worker_a;
    BattleThreadHandle worker_b;
    HANDLE event_a;
    HANDLE event_b;
    std::list<BackgroundBase *> renderers;
    std::list<BackgroundBase *> owned;
    BattleBaseEffect effect;
    BattleRenderVertex36 vertices[4];
    DesignTextureHandle textures[2];
    float drift_e0;
    float drift_e4;
    float drift_e8;
    float drift_ec;
    unsigned char reserved_f0[0x08];
    unsigned char effect_level;
    unsigned char reserved_f9[0x03];
    int effect_level_delta;
    float background_red_adjustment;
    float background_green_adjustment;
    float background_blue_adjustment;
    float background_offset_x;
    float background_offset_y;
    unsigned runtime_tick;

    BattleObjectManager();
    ~BattleObjectManager();

    void render_back_layer();
    void render_middle_layer();
    void render_front_layer();
    void update_background_runtime();
    void reset_render_state();
    void manager_worker_loop();
    void render_worker_loop();

    void render_tail();
    void apply_stage_projection(CSpriteEx *sprite);
    void dispatch_request(unsigned background_id, float fade_in_delta);
    void publish_stage(int stage, int fade_ticks, bool allow_queue);
};

typedef char BattleObjectManager_vertices_offset[
    offsetof(BattleObjectManager, vertices) == 0x48 ? 1 : -1];
typedef char BattleObjectManager_size_must_be_0x118[
    sizeof(BattleObjectManager) == 0x118 ? 1 : -1];
typedef char BattleObjectManager_running_offset_must_be_0x0c[
    offsetof(BattleObjectManager, running) == 0x0c ? 1 : -1];
typedef char BattleObjectManager_worker_a_offset_must_be_0x10[
    offsetof(BattleObjectManager, worker_a) == 0x10 ? 1 : -1];
typedef char BattleObjectManager_event_a_offset_must_be_0x20[
    offsetof(BattleObjectManager, event_a) == 0x20 ? 1 : -1];
typedef char BattleObjectManager_renderers_offset_must_be_0x28[
    offsetof(BattleObjectManager, renderers) == 0x28 ? 1 : -1];
typedef char BattleObjectManager_owned_offset_must_be_0x34[
    offsetof(BattleObjectManager, owned) == 0x34 ? 1 : -1];
typedef char BattleObjectManager_effect_offset_must_be_0x40[
    offsetof(BattleObjectManager, effect) == 0x40 ? 1 : -1];
typedef char BattleObjectManager_textures_offset_must_be_0xd8[
    offsetof(BattleObjectManager, textures) == 0xd8 ? 1 : -1];

typedef char BattleObjectManager_drift_offset_must_be_0xe0[
    offsetof(BattleObjectManager, drift_e0) == 0xe0 ? 1 : -1];
typedef char BattleObjectManager_effect_level_offset_must_be_0xf8[
    offsetof(BattleObjectManager, effect_level) == 0xf8 ? 1 : -1];
typedef char BattleObjectManager_background_red_adjustment_offset_must_be_0x100[
    offsetof(BattleObjectManager, background_red_adjustment) == 0x100 ? 1 : -1];
typedef char BattleObjectManager_runtime_tick_offset_must_be_0x114[
    offsetof(BattleObjectManager, runtime_tick) == 0x114 ? 1 : -1];

extern BattleObjectManager *g_battle_object_manager;
extern const unsigned char battle_object_effect_blob[0x4d0];

DWORD WINAPI battle_object_render_worker_proc(void *argument);
DWORD WINAPI battle_object_manager_worker_proc(void *argument);

} // namespace th105
