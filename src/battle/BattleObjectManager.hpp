#pragma once

#include "platform/BattleThreadHandle.hpp"
#include "engine/TextureHandleValue.hpp"

#include "battle/BattleRenderHelpers.hpp"
#include "battle/CBaseEffectLifetime.hpp"

#include <list>
#include <windows.h>
#include <stddef.h>

namespace th105 {

struct BattleRenderRequest {
    unsigned background_id;
    float fade_in_delta;
};
typedef char BattleRenderRequest_layout[sizeof(BattleRenderRequest) == 0x08 &&
                                                offsetof(BattleRenderRequest, fade_in_delta) == 0x04
                                            ? 1
                                            : -1];

struct BattleOverlayVertex {
    float screen_x;
    float screen_y;
    float screen_z;
    float reciprocal_w;
    unsigned diffuse_argb;
    float u0;
    float v0;
    float u1;
    float v1;
};
typedef char BattleOverlayVertex_size[sizeof(BattleOverlayVertex) == 0x24 ? 1 : -1];
typedef char BattleOverlayVertex_format[offsetof(BattleOverlayVertex, diffuse_argb) == 0x10 &&
                                                offsetof(BattleOverlayVertex, u0) == 0x14 &&
                                                offsetof(BattleOverlayVertex, u1) == 0x1c
                                            ? 1
                                            : -1];

struct BattleObjectManager {
    std::list<BattleRenderRequest> background_load_requests;
    unsigned char running;
    BattleThreadHandle background_load_thread;
    BattleThreadHandle background_release_thread;
    HANDLE background_load_event;
    HANDLE background_release_event;
    // The draw passes borrow from the active list. Retirement hands the
    // pointer to the release worker's owning queue.
    std::list<BackgroundBase *> active_backgrounds;
    std::list<BackgroundBase *> retired_backgrounds;
    CBaseEffect effect;
    BattleOverlayVertex overlay_quad[4];
    DesignTextureHandle overlay_texture_handles[2];
    float overlay_u0_scroll;
    float overlay_u1_scroll;
    float overlay_v0_scroll;
    float overlay_v1_scroll;
    unsigned char unused_after_scroll[0x08];
    unsigned char overlay_transparency;
    int overlay_transparency_delta;
    float background_red_adjustment;
    float background_green_adjustment;
    float background_blue_adjustment;
    float background_offset_x;
    float background_offset_y;
    unsigned background_update_tick;

    BattleObjectManager();
    ~BattleObjectManager();

    void render_back_layer();
    void render_middle_layer();
    void render_front_layer();
    void update_background_runtime();
    void reset_render_state();
    void background_release_worker_loop();
    void background_load_worker_loop();

    void render_tail();
    void apply_stage_projection(CSpriteEx *sprite);
    void dispatch_request(unsigned background_id, float fade_in_delta);
    void publish_stage(int stage, int fade_ticks, bool allow_queue);
};

typedef char BattleObjectManager_overlay_quad_offset
    [offsetof(BattleObjectManager, overlay_quad) == 0x48 ? 1 : -1];
typedef char BattleObjectManager_size_must_be_0x118[sizeof(BattleObjectManager) == 0x118 ? 1 : -1];
typedef char BattleObjectManager_running_offset_must_be_0x0c
    [offsetof(BattleObjectManager, running) == 0x0c ? 1 : -1];
typedef char BattleObjectManager_background_ownership_layout
    [offsetof(BattleObjectManager, background_load_requests) == 0x00 &&
             offsetof(BattleObjectManager, background_load_thread) == 0x10 &&
             offsetof(BattleObjectManager, background_release_thread) == 0x18 &&
             offsetof(BattleObjectManager, background_load_event) == 0x20 &&
             offsetof(BattleObjectManager, background_release_event) == 0x24 &&
             offsetof(BattleObjectManager, active_backgrounds) == 0x28 &&
             offsetof(BattleObjectManager, retired_backgrounds) == 0x34
         ? 1
         : -1];
typedef char BattleObjectManager_effect_offset_must_be_0x40
    [offsetof(BattleObjectManager, effect) == 0x40 ? 1 : -1];
typedef char BattleObjectManager_overlay_texture_handles_offset_must_be_0xd8
    [offsetof(BattleObjectManager, overlay_texture_handles) == 0xd8 ? 1 : -1];

typedef char BattleObjectManager_drift_offset_must_be_0xe0
    [offsetof(BattleObjectManager, overlay_u0_scroll) == 0xe0 ? 1 : -1];
typedef char BattleObjectManager_overlay_transparency_offset_must_be_0xf8
    [offsetof(BattleObjectManager, overlay_transparency) == 0xf8 ? 1 : -1];
typedef char BattleObjectManager_background_red_adjustment_offset_must_be_0x100
    [offsetof(BattleObjectManager, background_red_adjustment) == 0x100 ? 1 : -1];
typedef char BattleObjectManager_background_update_tick_offset
    [offsetof(BattleObjectManager, background_update_tick) == 0x114 ? 1 : -1];

extern BattleObjectManager *g_battle_object_manager;
extern const unsigned char battle_object_effect_blob[0x4d0];

unsigned long WINAPI battle_background_load_worker_entry(void *argument);
unsigned long WINAPI battle_background_release_worker_entry(void *argument);
} // namespace th105
