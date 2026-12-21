#pragma once

#include "battle/ComboModifiers.hpp"
#include "ui/design/DesignBaseLifetime.hpp"
#include "ui/design/DesignObjects.hpp"
#include <deque>
#include <stddef.h>

namespace th105 {

class Character;

// A combo modifier label (counter hit and the like) sliding in beside the
// combo count.
struct ComboLabel {
    float offset_x;
    int slide_timer;
    unsigned char modifier_slot;
    unsigned char reserved_09[3];
};

// The combo count layout (data/battle/combo.dat), shared by both sides.
class ComboDisplay {
public:
    CDesignBase design;
    unsigned char reserved_34[0x10];
    CDesignObjectBase *labels[ComboModifierSlotCount];
    int hits;
    int damage;
    float rate_percent;
    int limit;

    void load_combo();
    void release_combo();
    void render_combo(
        float x,
        float y,
        Character *fighter,
        std::deque<ComboLabel> *entries);
};

// One side's combo count: it slides in when a combo reaches two hits and
// stays for 180 frames after the last hit.
struct ComboCounter {
    ComboDisplay *display; // Borrowed from the HUD.
    Character *fighter;   // Borrowed from the fighter phase context.
    float slide_x;
    float y;
    int shown_hits;
    int slide_in;
    int visible_frames;
    // Highest mask reported on a hit-count change since the last reset.
    unsigned char reported_modifier_mask;
    unsigned char reserved_1d[3];
    std::deque<ComboLabel> labels;

    void bind(ComboDisplay *combo, Character *owner);
    void update();
    void render();
    // 0x0046A8A0: clear the HUD queue when collision starts a new exchange.
    void reset_combo();
};

typedef char InfoComboEntry_size_must_be_0x0c[
    sizeof(ComboLabel) == 0x0c ? 1 : -1];
typedef char InfoComboResourceRuntimeView_size_must_be_0x6c[
    sizeof(ComboDisplay) == 0x6c ? 1 : -1];
typedef char InfoComboDesignOffset[offsetof(ComboDisplay, design) == 0 ? 1 : -1];
typedef char InfoComboItemsOffset[offsetof(ComboDisplay, labels) == 0x44 ? 1 : -1];
typedef char InfoComboValuesOffset[offsetof(ComboDisplay, hits) == 0x5c ? 1 : -1];
typedef char InfoShortRecord34Runtime_size_must_be_0x34[
    sizeof(ComboCounter) == 0x34 ? 1 : -1];
typedef char ComboCounterQueueLayout[
    offsetof(ComboCounter, reported_modifier_mask) == 0x1c &&
    offsetof(ComboCounter, labels) == 0x20 ? 1 : -1];

} // namespace th105
