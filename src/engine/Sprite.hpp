#pragma once

#include <stddef.h>

#include "engine/ColorInterface.hpp"
#include "engine/TextureHandleValue.hpp"

struct SpriteVertex {
    float x;
    float y;
    float z;
    float rhw;
    unsigned int color;
    float u;
    float v;
};

class CSpriteBase : public IColor {
public:
    CSpriteBase() : texture_handle(0) {}
    th105::DesignTextureHandle texture_handle;
    virtual ~CSpriteBase() {}
    virtual void set_color(unsigned int color);
    virtual void set_vertex_colors(const unsigned int *colors);
    virtual void multiply_color(unsigned int color);
    SpriteVertex vertices[4];
    float texture_width;
    float texture_height;
};

class CSprite : public CSpriteBase {
public:
    CSprite() {}
    virtual ~CSprite() {}
    virtual void set_texture_options(th105::DesignTextureHandle handle, int x, int y, int width,
                                     int height, int pivot_x, int pivot_y);
    virtual void set_texture(th105::DesignTextureHandle handle, int x, int y, int width,
                             int height);
    virtual void render_rectangle(float left, float top, float right, float bottom);
    virtual void render(float x, float y);
    virtual void render_fvf4142(float x, float y);
    void set_scale(float x, float y)
    {
        scale_x = x;
        scale_y = y;
    }
    float pivot_x;
    float pivot_y;
    float scale_x;
    float scale_y;
    float angle;
};

struct SpritePoint3 {
    float x;
    float y;
    float z;
};

class CSpriteEx : public CSpriteBase {
public:
    virtual ~CSpriteEx() {}
    void set_texture_options(unsigned handle, int x, int y, int width, int height, int pivot_x,
                             int pivot_y);
    void set_texture_options(th105::DesignTextureHandle handle, int x, int y, int width, int height,
                             int pivot_x, int pivot_y);
    void reset_transform();
    void commit_transform();
    void translate(float x, float y, float z);
    void scale_x(float scale);
    void scale_x(float scale, float pivot);
    void scale_y(float scale);
    void scale_y(float scale, float pivot);
    void scale_z(float scale);
    void scale_z(float scale, float pivot);
    void scale_xyz_pivots(float x_scale, float y_scale, float z_scale, float x_pivot, float y_pivot,
                          float z_pivot);
    void rotate_xyz(float x_angle, float y_angle, float z_angle, float pivot_x, float pivot_y,
                    float pivot_z);
    void transform_six(float a, float b, float c, float d, float e, float f);
    void finalize_render();
    // Draw through the battle effect with a colour tint, an alpha and tint,
    // a luma tint or both (0x006654D0..0x006656E0); zero tints draw plainly.
    void render_rgb(float red, float green, float blue);
    void render_alpha_rgb(float alpha, float red, float green, float blue);
    void render_luma(float red, float green, float blue);
    void render_luma_alpha(float luma_red, float luma_green, float luma_blue, float alpha,
                           float red, float green, float blue);
    void set_uv_size(float width, float height);
    void set_texture(unsigned int handle, int x, int y, int width, int height);
    void set_texture(th105::DesignTextureHandle handle, int x, int y, int width, int height);

    SpritePoint3 source_quad[4];
    SpritePoint3 working_quad[4];
    float texcoord_width;
    float texcoord_height;
};

// Vector assignment copies 0xE8-byte elements and stores this vtable;
// position and action state belong to the outer object.
class CEffectSprite : public CSpriteEx {
public:
    virtual ~CEffectSprite() {}
};

typedef char IColor_size_must_be_0x04[sizeof(IColor) == 0x04 ? 1 : -1];
typedef char SpriteVertex_size_must_be_0x1c[sizeof(SpriteVertex) == 0x1c ? 1 : -1];
typedef char CSpriteBase_size_must_be_0x80[sizeof(CSpriteBase) == 0x80 ? 1 : -1];
typedef char CSpriteBase_first_color_offset_must_be_0x18
    [offsetof(CSpriteBase, vertices) + offsetof(SpriteVertex, color) == 0x18 ? 1 : -1];
typedef char CSprite_size_must_be_0x94[sizeof(CSprite) == 0x94 ? 1 : -1];
// Used by the texture and rendering methods.
typedef char CSprite_pivot_x_offset[offsetof(CSprite, pivot_x) == 0x80 ? 1 : -1];
typedef char CSprite_pivot_y_offset[offsetof(CSprite, pivot_y) == 0x84 ? 1 : -1];
typedef char CSprite_scale_x_offset[offsetof(CSprite, scale_x) == 0x88 ? 1 : -1];
typedef char CSprite_scale_y_offset[offsetof(CSprite, scale_y) == 0x8c ? 1 : -1];
typedef char CSprite_angle_offset[offsetof(CSprite, angle) == 0x90 ? 1 : -1];
typedef char SpritePoint3_size_must_be_0x0c[sizeof(SpritePoint3) == 0x0c ? 1 : -1];
typedef char CSpriteEx_size_must_be_0xe8[sizeof(CSpriteEx) == 0xe8 ? 1 : -1];
typedef char
    CSpriteEx_source_quad_offset_must_be_0x80[offsetof(CSpriteEx, source_quad) == 0x80 ? 1 : -1];
typedef char
    CSpriteEx_working_quad_offset_must_be_0xb0[offsetof(CSpriteEx, working_quad) == 0xb0 ? 1 : -1];
typedef char CEffectSprite_size_must_be_0xe8[sizeof(CEffectSprite) == 0xe8 ? 1 : -1];
