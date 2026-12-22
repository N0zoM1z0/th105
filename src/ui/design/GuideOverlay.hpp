#pragma once

#include "engine/Sprite.hpp"

namespace th105 {

struct GuideOverlay {
    bool visible;
    DesignTextureHandle texture;
    CSprite sprite;
    float scroll;
    float wrap_width;
    unsigned char alpha;

    GuideOverlay();
    ~GuideOverlay();
    void load(int guide_id);
    void update();
    void render();
};

typedef char GuideOverlay_size_must_be_0xa8[
    sizeof(GuideOverlay) == 0xA8 ? 1 : -1];

} // namespace th105
