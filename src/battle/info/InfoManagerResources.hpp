#pragma once

#include <stddef.h>
#include "battle/effects/EffectManager.hpp"

class CDesignObjectBase;

namespace th105 {

class Character;

typedef CEffectManager<InfoEffectObject> InfoEffectManager;

struct InfoDesignResourceSubobject {
    virtual void slot_00();
    virtual void slot_04();
    virtual void slot_08();
    virtual void slot_0c();
    virtual void load_design(const char *path);
    virtual int release_design();
};

struct PlayerInfoPanel {
    PlayerInfoPanel();
    ~PlayerInfoPanel();

    signed char mode_00;
    unsigned char align[3];
    float primary_height;
    union {
        float height_ratio_08;
        int story_health;
    };
    int gauge;
    union {
        int gauge_10;
        float story_progress;
    };
    union {
        InfoEffectManager *effect_manager_14;
        struct {
            unsigned char fade_alpha;
            unsigned char story_state_15[3];
        };
    };
    union {
        InfoEffectManager *story_context;
        Character *fighter_18;
    };
    union {
        ::CDesignObjectBase *primary_1c;
        Character *story_fighter;
    };
    ::CDesignObjectBase *secondary_20;
    ::CDesignObjectBase *group_24[5];
    ::CDesignObjectBase *group_38[5];
    ::CDesignObjectBase *group_4c[5];
    ::CDesignObjectBase *group_60[5];
    ::CDesignObjectBase *group_74[5];
    ::CDesignObjectBase *group_88[5];
    ::CDesignObjectBase *group_9c[5];
    ::CDesignObjectBase *group_b0[5];
    ::CDesignObjectBase *group_c4[5];
    InfoEffectObject *owned_effect[5];
    ::CDesignObjectBase *tail_ec;
    ::CDesignObjectBase *tail_f0;
    ::CDesignObjectBase *tail_f4;

    void initialize_46fd20(
        int index,
        InfoDesignResourceSubobject *upper,
        InfoDesignResourceSubobject *lower,
        InfoEffectManager *effect_manager);
    void bind_fighter(Character *fighter);
    void update_runtime();
    void render_470710(float shift);
    void emit_group_effect(int effect_id, int group_index);
};

typedef char PlayerInfoPanel_size_must_be_0xf8[
    sizeof(PlayerInfoPanel) == 0xf8 ? 1 : -1];
typedef char PlayerInfoPanel_group_24_offset_must_be_0x24[
    offsetof(PlayerInfoPanel, group_24) == 0x24 ? 1 : -1];
typedef char PlayerInfoPanel_owned_effect_offset_must_be_0xd8[
    offsetof(PlayerInfoPanel, owned_effect) == 0xd8 ? 1 : -1];

struct StoryInfoRecord80 {
    unsigned char reserved_00[8];
    int story_health;
    int gauge;
    float story_progress;
    unsigned char fade_alpha;
    unsigned char reserved_15[3];
    InfoEffectManager *story_context;
    Character *story_fighter;
    ::CDesignObjectBase *secondary_20;
    ::CDesignObjectBase *group_24[1];
    unsigned char reserved_28[0x38];
    ::CDesignObjectBase *group_60[5];
    ::CDesignObjectBase *group_74[3];

    void initialize_story(InfoDesignResourceSubobject *upper,
                                InfoDesignResourceSubobject *lower,
                                InfoEffectManager *context);
    void attach_story_fighter(Character *fighter);
    void bind_story_values_471a80();
    void update_story();
    void render(float shift);
};

typedef char StoryInfoRecordSize[sizeof(StoryInfoRecord80) == 0x80 ? 1 : -1];
typedef char StoryInfoRecordOffsets[
    offsetof(StoryInfoRecord80, story_fighter) == 0x1c &&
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
