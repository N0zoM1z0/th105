#pragma once
#include "engine/Sprite.hpp"
#include <new>
// The source returns an unclipped fraction. CGage handles the draw bounds.
struct IGageValue {
    virtual float value() = 0;
};
// RTTI: CGage -> CSprite -> CSpriteBase -> IColor.
class CGage : public CSprite {
public:
    enum FillMode { FILL_FROM_RIGHT = 0, FILL_FROM_BOTTOM = 1, FILL_FROM_LEFT = 2 };

    CGage();
    virtual ~CGage()
    {
        if (displayed_value != 0)
            ::operator delete(displayed_value);
    }
    virtual void render(float x, float y);
    virtual void render_fvf4142(float x, float y);
    float u_span, v_span;
    int fill_mode;               // Raw design kind minus two; kind 5 has no fill branch.
    IGageValue *displayed_value; // Owns the adapter, not the sampled value.
};
typedef char CGage_size[sizeof(CGage) == 0xA4 ? 1 : -1];
typedef char CGage_value_offset[offsetof(CGage, displayed_value) == 0xA0 ? 1 : -1];
