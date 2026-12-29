#pragma once

#include <map>
#include <stddef.h>
#include "battle/effects/EffectManager.hpp"
#include "ui/design/DesignBaseLifetime.hpp"

class CDesignObjectBase;

namespace th105 {

class Character;

typedef CEffectManager<InfoEffectObject> InfoEffectManager;

// Track banners for data/bgm/st00.ogg through st22.ogg, keyed by path.
enum { FirstBgmBannerAction = 900, BgmBannerTrackCount = 23 };
typedef std::map<unsigned int, unsigned short> BgmBannerActionMap;
extern BgmBannerActionMap g_bgm_banner_actions;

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
    ::CDesignObjectBase *spirit_repair_gauges[5];
    ::CDesignObjectBase *spirit_full[5];
    ::CDesignObjectBase *spirit_slot[5];
    ::CDesignObjectBase *spirit_broken[5];
    // Borrowed design objects, in slot order. Charge gauges also anchor the card sprites.
    ::CDesignObjectBase *card_charge_gauges[5];
    ::CDesignObjectBase *hidden_hand_slots[5];
    ::CDesignObjectBase *card_cost_markers[5];
    ::CDesignObjectBase *card_remainder_markers[5];
    InfoEffectObject *card_ready_glows[5]; // Pooled by effects; the panel requests retirement.
    ::CDesignObjectBase *round_mark_1;
    ::CDesignObjectBase *round_mark_2;
    ::CDesignObjectBase *round_mark_3;

    void initialize(int index, CDesignBase *upper, CDesignBase *lower,
                    InfoEffectManager *effect_manager);
    void bind_fighter(Character *fighter);
    void update_runtime();
    void render_hand(float shift);
    void emit_spirit_effect(int effect_id, int orb_index);
};

typedef char PlayerInfoPanel_size_must_be_0xf8[sizeof(PlayerInfoPanel) == 0xf8 ? 1 : -1];
typedef char PlayerInfoPanel_spirit_rows_layout[offsetof(PlayerInfoPanel, spirit_fill) == 0x24 &&
                                                        offsetof(PlayerInfoPanel,
                                                                 spirit_repair_gauges) == 0x38
                                                    ? 1
                                                    : -1];
typedef char
    PlayerInfoPanel_card_rows_layout[offsetof(PlayerInfoPanel, card_charge_gauges) == 0x88 &&
                                             offsetof(PlayerInfoPanel, hidden_hand_slots) == 0x9c &&
                                             offsetof(PlayerInfoPanel, card_cost_markers) == 0xb0 &&
                                             offsetof(PlayerInfoPanel, card_remainder_markers) ==
                                                 0xc4 &&
                                             offsetof(PlayerInfoPanel, card_ready_glows) == 0xd8
                                         ? 1
                                         : -1];

struct StoryOpponentPanel {
    unsigned char unused_head[8];
    int shown_health;
    int shown_trail;
    float countdown_seconds;
    unsigned char countdown_alpha;
    InfoEffectManager *effects;
    Character *opponent;
    ::CDesignObjectBase *health_bar;
    ::CDesignObjectBase *trail_bar;
    unsigned char unused_objects[0x48];
    ::CDesignObjectBase *countdown_number;
    ::CDesignObjectBase *secondary_countdown_number;
    ::CDesignObjectBase *countdown_companion;
    ::CDesignObjectBase *unused_upper_control;

    void initialize_story(CDesignBase *upper, CDesignBase *lower,
                          InfoEffectManager *effect_manager);
    void attach_story_fighter(Character *fighter);
    void bind_gauge_values();
    void update_story();
    void render(float shift);
};

typedef char StoryOpponentPanelLayout
    [sizeof(StoryOpponentPanel) == 0x80 && offsetof(StoryOpponentPanel, shown_health) == 0x08 &&
             offsetof(StoryOpponentPanel, shown_trail) == 0x0c &&
             offsetof(StoryOpponentPanel, countdown_seconds) == 0x10 &&
             offsetof(StoryOpponentPanel, countdown_alpha) == 0x14 &&
             offsetof(StoryOpponentPanel, opponent) == 0x1c &&
             offsetof(StoryOpponentPanel, health_bar) == 0x20 &&
             offsetof(StoryOpponentPanel, trail_bar) == 0x24 &&
             offsetof(StoryOpponentPanel, countdown_number) == 0x70 &&
             offsetof(StoryOpponentPanel, secondary_countdown_number) == 0x74 &&
             offsetof(StoryOpponentPanel, countdown_companion) == 0x78 &&
             offsetof(StoryOpponentPanel, unused_upper_control) == 0x7c
         ? 1
         : -1];

} // namespace th105
