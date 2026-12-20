#pragma once

#include <stddef.h>
#include "battle/effects/EffectManager.hpp"
#include "ui/design/DesignBaseLifetime.hpp"

class CDesignObjectBase;

namespace th105 {

class Character;

typedef CEffectManager<InfoEffectObject> InfoEffectManager;

struct PlayerInfoPanel {
    PlayerInfoPanel();
    ~PlayerInfoPanel();

    signed char side;
    unsigned char align[3];
    float first_card_width;
    float card_scale;
    int shown_health;
    int shown_trail;
    InfoEffectManager *effects;
    Character *fighter;
    ::CDesignObjectBase *health_bar;
    ::CDesignObjectBase *trail_bar;
    ::CDesignObjectBase *spirit_fill[5];
    ::CDesignObjectBase *spirit_repair[5];
    ::CDesignObjectBase *spirit_full[5];
    ::CDesignObjectBase *spirit_slot[5];
    ::CDesignObjectBase *spirit_broken[5];
    ::CDesignObjectBase *card_fill[5];
    ::CDesignObjectBase *group_9c[5];
    ::CDesignObjectBase *card_cost[5];
    ::CDesignObjectBase *card_held[5];
    InfoEffectObject *ready_glow[5];
    ::CDesignObjectBase *round_mark_1;
    ::CDesignObjectBase *round_mark_2;
    ::CDesignObjectBase *round_mark_3;

    void initialize(
        int index,
        CDesignBase *upper,
        CDesignBase *lower,
        InfoEffectManager *effect_manager);
    void bind_fighter(Character *fighter);
    void update_runtime();
    void render_hand(float shift);
    void emit_spirit_effect(int effect_id, int orb);
};

typedef char PlayerInfoPanel_size_must_be_0xf8[
    sizeof(PlayerInfoPanel) == 0xf8 ? 1 : -1];
typedef char PlayerInfoPanel_group_24_offset_must_be_0x24[
    offsetof(PlayerInfoPanel, spirit_fill) == 0x24 ? 1 : -1];
typedef char PlayerInfoPanel_owned_effect_offset_must_be_0xd8[
    offsetof(PlayerInfoPanel, ready_glow) == 0xd8 ? 1 : -1];

struct StoryInfoRecord80 {
    unsigned char reserved_00[8];
    int story_health;
    int gauge;
    float story_time_remaining_seconds;
    unsigned char fade_alpha;
    unsigned char reserved_15[3];
    InfoEffectManager *story_context;
    Character *story_fighter;
    ::CDesignObjectBase *secondary_20;
    ::CDesignObjectBase *group_24[1];
    unsigned char reserved_28[0x38];
    ::CDesignObjectBase *group_60[5];
    ::CDesignObjectBase *group_74[3];

    void initialize_story(CDesignBase *upper,
                                CDesignBase *lower,
                                InfoEffectManager *context);
    void attach_story_fighter(Character *fighter);
    void bind_story_values_471a80();
    void update_story();
    void render(float shift);
};

typedef char StoryInfoRecordSize[sizeof(StoryInfoRecord80) == 0x80 ? 1 : -1];
typedef char StoryInfoRecordOffsets[
    offsetof(StoryInfoRecord80, story_time_remaining_seconds) == 0x10 &&
    offsetof(StoryInfoRecord80, story_fighter) == 0x1c &&
    offsetof(StoryInfoRecord80, group_60) == 0x60 &&
    offsetof(StoryInfoRecord80, group_74) == 0x74 ? 1 : -1];

} // namespace th105
