#include "battle/background/BackgroundDerived.hpp"

namespace th105 {

BGCommon::BGCommon(int background_id, int variant) : BackgroundBase()
{
    initialize_common(background_id, variant);
}

BG02::~BG02()
{
}
BG04::~BG04()
{
}
BG16::~BG16()
{
}
BGCommon::~BGCommon()
{
}

void BG02::update()
{
    ++animation_tick;
}
void BG04::update()
{
    ++animation_tick;
}
void BG16::update()
{
    ++animation_tick;
}

void BG02::render_front()
{
}
void BG02::render_middle()
{
}
void BG04::render_middle()
{
}
void BGCommon::update()
{
}
void BGCommon::render_front()
{
}
void BGCommon::render_middle()
{
}

void BG04::render_back()
{
    render_base_sprites();
}
void BG16::render_back()
{
    render_base_sprites();
}
void BGCommon::render_back()
{
    render_base_sprites();
}

void BG02::apply_stage_projection(CSpriteEx *sprite)
{
    sprite->scale_x(1.0f);
    sprite->scale_y(0.30000001f);
    sprite->scale_z(1.0f);
    sprite->rotate_xyz(160.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    sprite->set_color(0x80000000u);
}

void BG04::apply_stage_projection(CSpriteEx *sprite)
{
    sprite->scale_x(1.0f);
    sprite->scale_y(0.30000001f);
    sprite->scale_z(1.0f);
    sprite->rotate_xyz(160.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    sprite->set_color(0x80000000u);
}

void BGCommon::apply_stage_projection(CSpriteEx *sprite)
{
    sprite->scale_x(1.0f);
    sprite->scale_y(0.30000001f);
    sprite->scale_z(1.0f);
    sprite->rotate_xyz(160.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    sprite->set_color(0x80000000u);
}

void BG16::apply_stage_projection(CSpriteEx *sprite)
{
    sprite->scale_x(1.0f);
    sprite->scale_y(0.30000001f);
    sprite->scale_z(1.0f);
    sprite->rotate_xyz(160.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    sprite->set_color(0x40ffffffu);
}

} // namespace th105
