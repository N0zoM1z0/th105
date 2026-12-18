// Keep the Design vtable renderers in native COFF with the source FP controls.
#pragma float_control(precise, on, push)
#pragma fenv_access(on)
#include "battle/animation/SpriteRectangleRender.cpp"
#include "SpriteRender.cpp"
#include "GageRender.cpp"

#pragma float_control(except, off, push)
void CGage::render_fvf4142(float x, float y)
{
    // The gauge's last vslot shares the primary sprite submission in 1.06a.
    submit_sprite(*this, x, y, 0x144);
}
#pragma float_control(pop)

#pragma fenv_access(off)
#pragma float_control(pop)
