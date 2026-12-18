#pragma once

#include "InfoComboRuntime.hpp"
#include "InfoLongRecordRuntime.hpp"
#include "InfoManagerResources.hpp"

namespace th105 {

struct CInfoManagerBase {
    CInfoManagerBase();
    virtual ~CInfoManagerBase();
    virtual void load_resources();
    virtual void release_resources();
    virtual void bind_fighters() = 0;
    virtual void update_info() = 0;
    virtual void render_info() = 0;
    virtual void emit_record_effect(int effect_id, int side, int index) = 0;

    InfoEffectManager effect_004;
    CDesignBase upper;
    CDesignBase lower;
    InfoComboResourceRuntimeView combo;
    InfoShortRecord34Runtime short_records[2];
    InfoLongRecord154Runtime long_records[2];
    CSprite *fighter_sprites[2];
    int ticks;
    float counter_488;
    UiDesignObject *numbers[2];
    int state_494;
};

struct CInfoManagerNormal : CInfoManagerBase {
    CInfoManagerNormal();
    virtual ~CInfoManagerNormal();
    virtual void load_resources();
    virtual void bind_fighters();
    virtual void update_info();
    virtual void render_info();
    virtual void emit_record_effect(int effect_id, int side, int index);

    BattleInfoRecordF8 records[2];
};

struct CInfoManagerStory : CInfoManagerBase {
    CInfoManagerStory();
    virtual ~CInfoManagerStory();
    virtual void load_resources();
    virtual void bind_fighters();
    virtual void update_info();
    virtual void render_info();
    virtual void emit_record_effect(int effect_id, int side, int index);
    void bind_story_values_471d00();
    void refresh_roster_state_471ec0();

    BattleInfoRecordF8 record_498;
    StoryInfoRecord80 record_590;
};

typedef char InfoManagerStorySize[sizeof(CInfoManagerStory) == 0x610 ? 1 : -1];
typedef char InfoManagerStoryRecords[offsetof(CInfoManagerStory, record_590) == 0x590 ? 1 : -1];
typedef char InfoManagerBaseSize[sizeof(CInfoManagerBase) == 0x498 ? 1 : -1];
typedef char InfoManagerBaseOffsets[
    offsetof(CInfoManagerBase, effect_004) == 0x004 &&
    offsetof(CInfoManagerBase, upper) == 0x098 &&
    offsetof(CInfoManagerBase, lower) == 0x0cc &&
    offsetof(CInfoManagerBase, combo) == 0x100 &&
    offsetof(CInfoManagerBase, short_records) == 0x16c &&
    offsetof(CInfoManagerBase, long_records) == 0x1d4 &&
    offsetof(CInfoManagerBase, state_494) == 0x494 ? 1 : -1];
typedef char InfoManagerNormalSize[sizeof(CInfoManagerNormal) == 0x688 ? 1 : -1];
typedef char InfoManagerNormalRecords[offsetof(CInfoManagerNormal, records) == 0x498 ? 1 : -1];

} // namespace th105
