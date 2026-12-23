#pragma once

#include "D3DBackend.hpp"
#include "D3DRenderStates.hpp"
#include "TextureHandleValue.hpp"

#include <stddef.h>
#include "engine/FramePresent.hpp"

namespace th105 {

struct IRestore {
    virtual void on_device_lost() = 0;
    virtual void on_device_reset() = 0;
};

enum RenderBlendMode {
    RenderBlendUncached = 0,
    RenderBlendAlpha = 1,
    RenderBlendAdditive = 2,
    RenderBlendReverseSubtract = 3,
    RenderBlendMultiply = 4
};

enum StencilPass {
    StencilToggle = 1,
    StencilWriteReference = 2,
    StencilTestReference = 3,
    StencilClear = 4
};

struct RenderStateCache {
    int blend_mode;
    int sampler_filter;
    int cull_mode;
    int stencil_pass;
    unsigned char depth_test;
    unsigned char depth_write;
    unsigned depth_compare;
    unsigned char alpha_blend;
    unsigned char alpha_test;
    unsigned char stencil_argument;
};

struct CRenderer : IRestore {
    CRenderer();

    D3DDevice9 *device;
    unsigned unused_after_device;
    RenderStateCache render_state;
    unsigned char unused_before_present[2];
    unsigned char frame_pending_present;
    unsigned unused_present_state;
    unsigned clear_color;

    bool begin_frame();
    void finish_frame();
    void prepare_frame();
    void set_sampler_filter(int filter);
    D3DHResult set_sampler_state(unsigned sampler, unsigned state, unsigned value);
    D3DHResult submit_primitive(unsigned primitive_type, unsigned primitive_count,
                                const void *vertices, unsigned stride, unsigned fvf);
    D3DHResult submit_textured_primitive(DesignTextureHandle texture_handle,
                                         unsigned primitive_type, unsigned primitive_count,
                                         const void *vertices, unsigned stride, unsigned fvf);
    int draw_line(float x1, float y1, float x2, float y2, unsigned color);
    int draw_rect(float left, float top, float right, float bottom, unsigned color,
                  unsigned char filled);
    int draw_rect_int(const int *rect, unsigned color, unsigned char filled);
    void set_blend_mode(int mode);
    void set_alpha_state(unsigned char blend_enable, unsigned char test_enable);
    int set_depth_state(unsigned char test_enable, unsigned char write_enable);
    int set_depth_compare(int compare);
    void set_cull_mode(int mode);
    int apply_stencil_pass(int pass, unsigned char argument);

    virtual void on_device_lost();
    virtual void on_device_reset();
};

extern CRenderer g_renderer;

typedef char RenderStateCache_layout[sizeof(RenderStateCache) == 0x1c &&
                                             offsetof(RenderStateCache, sampler_filter) == 0x04 &&
                                             offsetof(RenderStateCache, cull_mode) == 0x08 &&
                                             offsetof(RenderStateCache, stencil_pass) == 0x0c &&
                                             offsetof(RenderStateCache, depth_test) == 0x10 &&
                                             offsetof(RenderStateCache, depth_write) == 0x11 &&
                                             offsetof(RenderStateCache, depth_compare) == 0x14 &&
                                             offsetof(RenderStateCache, alpha_blend) == 0x18 &&
                                             offsetof(RenderStateCache, alpha_test) == 0x19 &&
                                             offsetof(RenderStateCache, stencil_argument) == 0x1a
                                         ? 1
                                         : -1];
typedef char CRenderer_size_must_be_0x34[sizeof(CRenderer) == 0x34 ? 1 : -1];
typedef char CRenderer_device_offset_must_be_0x04[offsetof(CRenderer, device) == 0x04 ? 1 : -1];
typedef char
    CRenderer_state_offset_must_be_0x0c[offsetof(CRenderer, render_state) == 0x0c ? 1 : -1];
typedef char CRenderer_frame_pending_present_offset_must_be_0x2a
    [offsetof(CRenderer, frame_pending_present) == 0x2a ? 1 : -1];
typedef char
    CRenderer_clear_color_offset_must_be_0x30[offsetof(CRenderer, clear_color) == 0x30 ? 1 : -1];

} // namespace th105
