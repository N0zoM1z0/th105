#pragma once

#include <stddef.h>
#include "EffectManager.hpp"

namespace th105 {

struct Fighter;
struct UiDesignObject;

typedef CEffectManager<InfoEffectObject> InfoEffectManager;

struct InfoDesignResourceSubobject {
    virtual void slot_00();
    virtual void slot_04();
    virtual void slot_08();
    virtual void slot_0c();
    virtual void load_design(const char *path);
    virtual int release_design();
};

struct BattleInfoRecordF8 {
    BattleInfoRecordF8();
    ~BattleInfoRecordF8();

    signed char mode_00;
    unsigned char align_01[3];
    float primary_height_04;
    union {
        float height_ratio_08;
        int story_health_08;
    };
    int gauge_0c;
    union {
        int gauge_10;
        float story_progress_10;
    };
    union {
        InfoEffectManager *effect_manager_14;
        struct {
            unsigned char fade_alpha_14;
            unsigned char story_state_15[3];
        };
    };
    union {
        InfoEffectManager *story_context_18;
        Fighter *fighter_18;
    };
    union {
        UiDesignObject *primary_1c;
        Fighter *story_fighter_1c;
    };
    UiDesignObject *secondary_20;
    UiDesignObject *group_24[5];
    UiDesignObject *group_38[5];
    UiDesignObject *group_4c[5];
    UiDesignObject *group_60[5];
    UiDesignObject *group_74[5];
    UiDesignObject *group_88[5];
    UiDesignObject *group_9c[5];
    UiDesignObject *group_b0[5];
    UiDesignObject *group_c4[5];
    void *owned_effect_d8[5];
    UiDesignObject *tail_ec;
    UiDesignObject *tail_f0;
    UiDesignObject *tail_f4;

    void initialize_46fd20(
        int index,
        InfoDesignResourceSubobject *upper,
        InfoDesignResourceSubobject *lower,
        InfoEffectManager *effect_manager);
    void bind_fighter_46fa90(Fighter *fighter);
    void update_runtime_46ff30();
    void render_470710(float shift);
    void emit_group_effect_46f9f0(int effect_id, int group_index);
};

typedef char BattleInfoRecordF8_size_must_be_0xf8[
    sizeof(BattleInfoRecordF8) == 0xf8 ? 1 : -1];
typedef char BattleInfoRecordF8_group_24_offset_must_be_0x24[
    offsetof(BattleInfoRecordF8, group_24) == 0x24 ? 1 : -1];
typedef char BattleInfoRecordF8_owned_effect_offset_must_be_0xd8[
    offsetof(BattleInfoRecordF8, owned_effect_d8) == 0xd8 ? 1 : -1];

struct StoryInfoRecord80 {
    unsigned char reserved_00[8];
    int story_health_08;
    int gauge_0c;
    float story_progress_10;
    unsigned char fade_alpha_14;
    unsigned char reserved_15[3];
    InfoEffectManager *story_context_18;
    Fighter *story_fighter_1c;
    UiDesignObject *secondary_20;
    UiDesignObject *group_24[1];
    unsigned char reserved_28[0x38];
    UiDesignObject *group_60[5];
    UiDesignObject *group_74[3];

    void initialize_story_471c10(InfoDesignResourceSubobject *upper,
                                InfoDesignResourceSubobject *lower,
                                InfoEffectManager *context);
    void attach_story_fighter_471be0(Fighter *fighter);
    void bind_story_values_471a80();
    void update_story_471930();
    void render(float shift);
};

typedef char StoryInfoRecordSize[sizeof(StoryInfoRecord80) == 0x80 ? 1 : -1];
typedef char StoryInfoRecordOffsets[
    offsetof(StoryInfoRecord80, story_fighter_1c) == 0x1c &&
    offsetof(StoryInfoRecord80, group_60) == 0x60 &&
    offsetof(StoryInfoRecord80, group_74) == 0x74 ? 1 : -1];

struct InfoManagerResourceView {
    __forceinline InfoEffectManager &effect_manager_04()
    {
        return *reinterpret_cast<InfoEffectManager *>(
            reinterpret_cast<unsigned char *>(this) + 0x04);
    }

    __forceinline InfoDesignResourceSubobject &upper_design_98()
    {
        return *reinterpret_cast<InfoDesignResourceSubobject *>(
            reinterpret_cast<unsigned char *>(this) + 0x98);
    }

    __forceinline InfoDesignResourceSubobject &lower_design_cc()
    {
        return *reinterpret_cast<InfoDesignResourceSubobject *>(
            reinterpret_cast<unsigned char *>(this) + 0xcc);
    }

};

} // namespace th105
