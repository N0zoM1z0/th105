#pragma once
#include "ui/design/DesignObjects.hpp"

#include "ScriptCommandRegistry.hpp"
#include "battle/effects/SystemEffectManager.hpp"
#include "ui/design/DesignBaseLifetime.hpp"
#include "ui/design/Tile.hpp"
#include "assets/TextFontOwner.hpp"

#include <list>
#include <map>
#include <stddef.h>
#include <string>

class SystemEffectObject;

class CInputManager;

namespace th105 {

using ::CInputManager;

// The result resource owns one CDesignBase, four primary design objects, three
// secondary position objects, one tile, and three parallel value/color/scale
// arrays.  Runtime methods below independently exercise every named tail field.
struct ScenarioResultResource {
    enum Phase { FadeIn = 0, RevealRanks = 1, AwaitAdvance = 2, FadeOut = 3 };
    enum RankRow { DamageRank = 0, TimeRank = 1, SpellRank = 2, RankCount = 3 };
    enum { InitialRankLevel = 3 };

    unsigned char active;
    signed char phase;
    int phase_frame;
    CDesignBase result_design;
    ::CDesignObjectBase *panels[1 + RankCount];
    ::CDesignObjectBase *rank_anchors[RankCount];
    DesignTextureHandle rank_font_texture;
    CTile rank_icon;
    int rank_levels[RankCount];
    unsigned int rank_icon_argb[RankCount];
    float rank_icon_scale[RankCount];
    unsigned char presentation_alpha;

    ScenarioResultResource();
    ~ScenarioResultResource();
    void start();
    void hide_and_reset();
    void apply_rank_deltas(int damage_delta, int time_delta, int spell_delta);
    void begin_dismissal();
    void reset();
    void update_rank_icon(int index, int reveal_frame);
    void render();
    bool update();
};

typedef char
    ScenarioResultResource_size_must_be_0x128[sizeof(ScenarioResultResource) == 0x128 ? 1 : -1];
typedef char ScenarioResultResource_offsets
    [offsetof(ScenarioResultResource, phase) == 0x01 &&
             offsetof(ScenarioResultResource, phase_frame) == 0x04 &&
             offsetof(ScenarioResultResource, result_design) == 0x08 &&
             offsetof(ScenarioResultResource, panels) == 0x3c &&
             offsetof(ScenarioResultResource, rank_anchors) == 0x4c &&
             offsetof(ScenarioResultResource, rank_icon) == 0x5c &&
             offsetof(ScenarioResultResource, rank_levels) == 0x100 &&
             offsetof(ScenarioResultResource, rank_icon_argb) == 0x10c &&
             offsetof(ScenarioResultResource, rank_icon_scale) == 0x118 &&
             offsetof(ScenarioResultResource, presentation_alpha) == 0x124
         ? 1
         : -1];

struct ScenarioRenderEntry {
    DesignTextureHandle resource_handle;
    CSprite sprite;
    unsigned char alpha;
    signed char delta;

    __forceinline ScenarioRenderEntry()
    {
        alpha = 0;
        delta = 5;
        resource_handle = 0;
    }

    ~ScenarioRenderEntry();
};

typedef char ScenarioRenderEntry_size_must_be_0x9c[sizeof(ScenarioRenderEntry) == 0x9c ? 1 : -1];

struct ScenarioTextEntryDC {
    DesignTextureHandle resource_handle;
    CSprite sprite;
    std::string character_directory;
    unsigned char unused_color_byte;
    unsigned char dialogue_red, dialogue_green, dialogue_blue;
    int base_x, base_y;
    int slide_distance;
    int vertical_offset;
    int unfocused_offset;
    int slide_out_frames;
    int pending_system_command;
    signed char fighter_slot, facing;
    signed char show_requested, focused, system_command_pending, visible;

    ScenarioTextEntryDC() throw();
    ~ScenarioTextEntryDC();
    void render_dynamic();
    int update_dynamic_state();
};

typedef char ScenarioTextEntryDC_size_must_be_0xdc[sizeof(ScenarioTextEntryDC) == 0xdc ? 1 : -1];
typedef char ScenarioTextEntryDC_portrait_offsets
    [offsetof(ScenarioTextEntryDC, character_directory) == 0x98 &&
             offsetof(ScenarioTextEntryDC, dialogue_red) == 0xb5 &&
             offsetof(ScenarioTextEntryDC, base_x) == 0xb8 &&
             offsetof(ScenarioTextEntryDC, slide_distance) == 0xc0 &&
             offsetof(ScenarioTextEntryDC, unfocused_offset) == 0xc8 &&
             offsetof(ScenarioTextEntryDC, slide_out_frames) == 0xcc &&
             offsetof(ScenarioTextEntryDC, visible) == 0xd9
         ? 1
         : -1];
typedef char ScenarioTextEntryDC_command_offsets
    [offsetof(ScenarioTextEntryDC, pending_system_command) == 0xd0 &&
             offsetof(ScenarioTextEntryDC, fighter_slot) == 0xd4 &&
             offsetof(ScenarioTextEntryDC, system_command_pending) == 0xd8
         ? 1
         : -1];

class CScenarioData : public ::Environment {
public:
    CScenarioData();
    virtual void configure(CInputManager *input);
    void set_effect_color_bytes(unsigned char red, unsigned char green, unsigned char blue);
    virtual void clear_runtime();
    virtual signed char update();
    virtual void render();

    enum { DialogueWindowOpenHalfHeight = 40 };

    SystemEffectManager< ::SystemEffectObject> system_effects;
    CInputManager *input;
    TextFontOwner dialogue_font;
    TextFontConfig dialogue_font_config;
    int dialogue_window_half_height;
    int dialogue_window_argb;
    std::map<std::string, ScenarioTextEntryDC> actors;
    std::list<ScenarioRenderEntry> background_layers;
    std::list<ScenarioRenderEntry> cg_layers;
    std::list<ScenarioRenderEntry> dialogue_text_layers;
    CScript script;
    ScenarioResultResource story_result;
    std::string dialogue_markup;
    std::string dialogue_color_open_tag;
    std::string dialogue_speaker_key;
    unsigned char command_dispatch_paused;
    unsigned char dialogue_window_requested;
    unsigned char unread_reset_flag;
    unsigned char scenario_end_pending;
    unsigned char dialogue_page_reset_pending;
    unsigned char advance_without_input;
    int staff_roll_requested;
    int script_sleep_frames;
    int advance_delay_frames;
    int dialogue_text_fade_in_step;

    bool load_story_page(const char *path);
    signed char advance_until_ready();
    void reset_runtime_state();
    unsigned char select_label(std::string label);
    void trim_render_entries_and_begin_fade();
    void rebuild_text(std::string *text);
    void update_list(std::list<ScenarioRenderEntry> *entries);
    void install_character(std::string actor_key, std::string character_directory, int slot, int x,
                           int y, unsigned char red, unsigned char green, unsigned char blue);
};

typedef char CScenarioData_size_must_be_0x524[sizeof(CScenarioData) == 0x524 ? 1 : -1];
typedef char CScenarioData_dialogue_font_offsets[offsetof(CScenarioData, dialogue_font) == 0x68 &&
                                                         offsetof(CScenarioData,
                                                                  dialogue_font_config) == 0x1fc
                                                     ? 1
                                                     : -1];
typedef char CScenarioData_dialogue_window_offsets
    [offsetof(CScenarioData, dialogue_window_half_height) == 0x324 &&
             offsetof(CScenarioData, dialogue_window_argb) == 0x328 &&
             offsetof(CScenarioData, dialogue_text_layers) == 0x350 &&
             offsetof(CScenarioData, dialogue_window_requested) == 0x50d &&
             offsetof(CScenarioData, dialogue_text_fade_in_step) == 0x520
         ? 1
         : -1];
typedef char CScenarioData_dialogue_page_offsets
    [offsetof(CScenarioData, dialogue_markup) == 0x4b8 &&
             offsetof(CScenarioData, dialogue_color_open_tag) == 0x4d4 &&
             offsetof(CScenarioData, dialogue_speaker_key) == 0x4f0 &&
             offsetof(CScenarioData, dialogue_page_reset_pending) == 0x510
         ? 1
         : -1];
typedef char CScenarioData_script_control_offsets
    [offsetof(CScenarioData, command_dispatch_paused) == 0x50c &&
             offsetof(CScenarioData, scenario_end_pending) == 0x50f &&
             offsetof(CScenarioData, advance_without_input) == 0x511 &&
             offsetof(CScenarioData, staff_roll_requested) == 0x514 &&
             offsetof(CScenarioData, script_sleep_frames) == 0x518 &&
             offsetof(CScenarioData, advance_delay_frames) == 0x51c
         ? 1
         : -1];
typedef char
    CScenarioData_map_offset_must_be_0x32c[offsetof(CScenarioData, actors) == 0x32c ? 1 : -1];
typedef char CScenarioData_background_offsets[offsetof(CScenarioData, background_layers) == 0x338 &&
                                                      offsetof(CScenarioData, cg_layers) == 0x344
                                                  ? 1
                                                  : -1];
typedef char
    CScenarioData_script_offset_must_be_0x35c[offsetof(CScenarioData, script) == 0x35c ? 1 : -1];
typedef char
    CScenarioData_result_offset_must_be_0x390[offsetof(CScenarioData, story_result) == 0x390 ? 1
                                                                                             : -1];

} // namespace th105
