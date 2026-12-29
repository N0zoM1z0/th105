#pragma once

// IColor is four bytes (RTTI .?AUIColor@@). The texture handle at +4 belongs
// to CSpriteBase.
struct IColor {
public:
    virtual ~IColor() {}
    virtual void set_color(unsigned int color) = 0;
    virtual void set_vertex_colors(const unsigned int *colors) = 0;
    virtual void multiply_color(unsigned int color) = 0;
};
