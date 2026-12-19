#pragma once

#include "ui/design/DesignBaseLifetime.hpp"
#include "ui/design/DesignObjects.hpp"
#include <deque>
#include <stddef.h>

namespace th105 {

class Character;

struct InfoComboEntry {
    float value_00;
    int timer_04;
    unsigned char item_index;
    unsigned char reserved_09[3];
};

class InfoComboResourceRuntimeView {
public:
    CDesignBase design;
    unsigned char reserved_34[0x10];
    CDesignObjectBase *items[6];
    int value_5c;
    int value_60;
    float value_64;
    int value_68;

    void load_combo();
    void release_combo();
    void render_combo(
        float x,
        float y,
        Character *fighter,
        std::deque<InfoComboEntry> *entries);
};

struct InfoShortRecord34Runtime {
    InfoComboResourceRuntimeView *combo_00;
    Character *fighter_04;
    float x_08;
    float y_0c;
    int previous_value;
    int timer_14;
    int progress;
    unsigned char active_mask;
    unsigned char reserved_1d[3];
    std::deque<InfoComboEntry> entries_20;

    void bind_46a620(InfoComboResourceRuntimeView *combo, Character *fighter);
    void update_46ac30();
    void render_46a800();
    // 0x0046A8A0: clear the combo display when a combo ends.
    void reset_combo();
};

typedef char InfoComboEntry_size_must_be_0x0c[
    sizeof(InfoComboEntry) == 0x0c ? 1 : -1];
typedef char InfoComboResourceRuntimeView_size_must_be_0x6c[
    sizeof(InfoComboResourceRuntimeView) == 0x6c ? 1 : -1];
typedef char InfoComboDesignOffset[offsetof(InfoComboResourceRuntimeView, design) == 0 ? 1 : -1];
typedef char InfoComboItemsOffset[offsetof(InfoComboResourceRuntimeView, items) == 0x44 ? 1 : -1];
typedef char InfoComboValuesOffset[offsetof(InfoComboResourceRuntimeView, value_5c) == 0x5c ? 1 : -1];
typedef char InfoShortRecord34Runtime_size_must_be_0x34[
    sizeof(InfoShortRecord34Runtime) == 0x34 ? 1 : -1];
typedef char InfoShortRecord34Runtime_entries_offset_must_be_0x20[
    offsetof(InfoShortRecord34Runtime, entries_20) == 0x20 ? 1 : -1];

} // namespace th105
