#pragma once

#include "engine/Sprite.hpp"
#include "engine/TextureHandleValue.hpp"
#include <stddef.h>

namespace th105 {

// The character portrait (data/stand/cutin) that slides across the screen
// when the fighter declares a spell card: it slides in for 30 frames,
// holds, then fades out.
struct SpellCutIn {
    DesignTextureHandle handle;
    CSprite sprite;
    int side;
    // 0 sliding in, 1 holding, 2 fading out, -1 hidden.
    int state;
    int timer;
    float x;
    unsigned char alpha;

    ~SpellCutIn();
    // 0x004651E0: load the portrait; the right side's is mirrored.
    void load(int character_key, int side);
    // 0x004652B0
    void start();
    // 0x004652F0
    void update();
    // 0x004653F0
    void render();
};

typedef char SpellCutInSize[sizeof(SpellCutIn) == 0xac ? 1 : -1];
typedef char SpellCutInSprite[offsetof(SpellCutIn, sprite) == 4 ? 1 : -1];
typedef char SpellCutInSide[offsetof(SpellCutIn, side) == 0x98 ? 1 : -1];
typedef char SpellCutInAlpha[offsetof(SpellCutIn, alpha) == 0xa8 ? 1 : -1];

} // namespace th105
