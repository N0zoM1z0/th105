#pragma once

#include "InfoCombo.hpp"
#include "SpellCardBanner.hpp"
#include "InfoManagerResources.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "battle/BattleState.hpp"

namespace th105 {

// The battle HUD (g_info_manager, 0x006FBCA8). RTTI places the empty
// Environment base at +4, over the HUD's effect manager.
struct CInfoManagerBase : ::Environment {
    CInfoManagerBase();
    virtual ~CInfoManagerBase();
    virtual void load_resources();
    virtual void release_resources();
    virtual void bind_fighters() = 0;
    virtual void update_info() = 0;
    virtual void render_info() = 0;
    virtual void emit_record_effect(int effect_id, int side, int index) = 0;

    // 0x0046E9D0: spawn a HUD effect.
    InfoEffectObject *emit_effect(int effect_id, float x, float y, int facing, int flag);
    // 0x0046EA10: a HUD effect at the screen centre.
    InfoEffectObject *publish_transition_effect(int effect_id);
    // 0x0046EB00: the current BGM's banner, entering from the right at y.
    void show_bgm_banner(float y);

    InfoEffectManager hud_effects;
    CDesignBase upper;
    CDesignBase lower;
    ComboDisplay combo_display;
    ComboCounter combo_counters[2];
    SpellCardBanner spell_banners[2];
    CSprite *fighter_portraits[2];
    int update_ticks;
    float weather_seconds;
    ::CDesignObjectBase *weather_numbers[2];
    // Frames of the HUD's slide-in, counted up to 30 and back down.
    int slide_progress;
};

struct CInfoManager : CInfoManagerBase {
    CInfoManager();
    virtual ~CInfoManager();
    virtual void load_resources();
    virtual void bind_fighters();
    virtual void update_info();
    virtual void render_info();
    virtual void emit_record_effect(int effect_id, int side, int index);

    PlayerInfoPanel records[2];
};

struct CInfoManagerStory : CInfoManagerBase {
    CInfoManagerStory();
    virtual ~CInfoManagerStory();
    virtual void load_resources();
    virtual void bind_fighters();
    virtual void update_info();
    virtual void render_info();
    virtual void emit_record_effect(int effect_id, int side, int index);
    void bind_opponent_gauge_values();
    void bind_story_opponent();

    PlayerInfoPanel player_panel;
    StoryOpponentPanel opponent_panel;
};

typedef char InfoManagerStorySize[sizeof(CInfoManagerStory) == 0x610 ? 1 : -1];
typedef char InfoManagerStoryPanels[offsetof(CInfoManagerStory, player_panel) == 0x498 &&
                                            offsetof(CInfoManagerStory, opponent_panel) == 0x590
                                        ? 1
                                        : -1];
typedef char InfoManagerBaseSize[sizeof(CInfoManagerBase) == 0x498 ? 1 : -1];
typedef char
    InfoManagerBaseOffsets[offsetof(CInfoManagerBase, hud_effects) == 0x004 &&
                                   offsetof(CInfoManagerBase, upper) == 0x098 &&
                                   offsetof(CInfoManagerBase, lower) == 0x0cc &&
                                   offsetof(CInfoManagerBase, combo_display) == 0x100 &&
                                   offsetof(CInfoManagerBase, combo_counters) == 0x16c &&
                                   offsetof(CInfoManagerBase, spell_banners) == 0x1d4 &&
                                   offsetof(CInfoManagerBase, fighter_portraits) == 0x47c &&
                                   offsetof(CInfoManagerBase, update_ticks) == 0x484 &&
                                   offsetof(CInfoManagerBase, slide_progress) == 0x494
                               ? 1
                               : -1];
typedef char InfoManagerNormalSize[sizeof(CInfoManager) == 0x688 ? 1 : -1];
typedef char InfoManagerNormalRecords[offsetof(CInfoManager, records) == 0x498 ? 1 : -1];

} // namespace th105
