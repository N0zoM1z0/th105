#pragma once
#include "engine/Sprite.hpp"
// RTTI: CTile -> CSpriteBase -> IColor, with four inherited virtual slots.
class CTile : public CSpriteBase {
public:
    CTile() {}
    virtual ~CTile() {}
    void set_texture(unsigned handle, int x, int y, int width, int height);
    void set_texture_options(unsigned handle, int x, int y, int width, int height, int pivot_x,
                             int pivot_y);
    void render(float x, float y, int column, int row);
    float pivot_x, pivot_y, scale_x, scale_y, angle;
    float u_origin, v_origin, u_step, v_step;
};
typedef char CTile_size[sizeof(CTile) == 0xa4 ? 1 : -1];
typedef char CTile_pivot[offsetof(CTile, pivot_x) == 0x80 ? 1 : -1];
typedef char CTile_uv[offsetof(CTile, u_step) == 0x9c ? 1 : -1];
