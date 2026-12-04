#pragma once

#include "ScriptCommandRegistry.hpp"
#include "SystemEffectManager.hpp"
#include "ui/DesignBaseLifetime.hpp"
#include "ui/UiPrimitives.hpp"
#include "ui/Tile.hpp"

#include <list>
#include <map>
#include <stddef.h>
#include <string>

class SystemEffectObject;

class CInputManager;

namespace th105 {

using ::CInputManager;

struct ScenarioEffectConfig128 {
    char text_000[0x100];
    unsigned char color_100[6];
    unsigned char reserved_106[2];
    int count_108;
    int duration_10c;
    unsigned char flag_110;
    unsigned char flag_111;
    unsigned char flag_112;
    unsigned char reserved_113;
    int interval_114;
    int mode_118;
    int state_11c;
    int option_120;
    int option_124;
};

typedef char ScenarioEffectConfig128_size_must_be_0x128[
    sizeof(ScenarioEffectConfig128) == 0x128 ? 1 : -1];

// Legacy field-name view of TextFontOwner194, not a polymorphic effect object.
// Native411430/4114C0 own the font/DC lifetime. The separate454F10 virtual
// advance loop belongs to the enclosing524-byte CScenarioData, not this member.
struct ScenarioEffectOwner194 {
    ScenarioEffectOwner194();
    ~ScenarioEffectOwner194();
    void *dc_000;
    void *field_004;
    void *field_008;
    ScenarioEffectConfig128 config_00c;
    unsigned char reserved_134[0x10];
    void *field_144;
    unsigned char reserved_148[0x0c];
    unsigned int *colors_154;
    unsigned int *allocated_colors_158;
    std::list<void *> payloads_15c;
    unsigned int packed_color_168;
    unsigned int field_16c;
    std::string text_170;
    unsigned int field_18c;
    unsigned int field_190;

    void configure(const ScenarioEffectConfig128 *config);
};

typedef char ScenarioEffectOwner194_size_must_be_0x194[
    sizeof(ScenarioEffectOwner194) == 0x194 ? 1 : -1];

// The result resource owns one CDesignBase, four primary design objects, three
// secondary position objects, one tile, and three parallel value/color/scale
// arrays.  Runtime methods below independently exercise every named tail field.
struct ScenarioResultPositionObject {
    virtual void slot_00();
    virtual void set_color(unsigned int color);
    float x_04;
    float y_08;
    unsigned char reserved_0c[8];
    unsigned char enabled_14;
};

struct ScenarioResultSecondaryObject {
    void *vtable_00;
    unsigned char reserved_04[8];
    float x_0c;
    float y_10;
};

struct ScenarioResultResource {
    unsigned char state_000;
    signed char phase_001;
    unsigned char reserved_002[2];
    int counter_004;
    CDesignBase design_008;
    ScenarioResultPositionObject *primary_03c[4];
    ScenarioResultSecondaryObject *secondary_04c[3];
    DesignTextureHandle texture_058;
    CTile tile_05c;
    int values_100[3];
    unsigned int colors_10c[3];
    float scales_118[3];
    unsigned char alpha_124;
    unsigned char reserved_125[3];

    ScenarioResultResource();
    ~ScenarioResultResource();
    void start();
    void hide_and_reset();
    void add_nonnegative(int first, int second, int third);
    void enter_phase_three();
    void reset();
    void set_entry_level(int index, int value);
    void render();
    bool update();
};

typedef char ScenarioResultResource_size_must_be_0x128[
    sizeof(ScenarioResultResource) == 0x128 ? 1 : -1];
typedef char ScenarioResultResource_design_offset_must_be_0x08[
    offsetof(ScenarioResultResource, design_008) == 0x08 ? 1 : -1];
typedef char ScenarioResultResource_tile_offset_must_be_0x5c[
    offsetof(ScenarioResultResource, tile_05c) == 0x5c ? 1 : -1];
typedef char ScenarioResultResource_values_offset_must_be_0x100[
    offsetof(ScenarioResultResource, values_100) == 0x100 ? 1 : -1];
typedef char ScenarioResultResource_alpha_offset_must_be_0x124[
    offsetof(ScenarioResultResource, alpha_124) == 0x124 ? 1 : -1];

struct ScenarioRenderEntry9C {
    DesignTextureHandle resource_handle_000;
    CSprite sprite_004;
    unsigned char alpha_098;
    signed char delta_099;

    __forceinline ScenarioRenderEntry9C()
    {
        alpha_098 = 0;
        delta_099 = 5;
        resource_handle_000 = 0;
    }

    ~ScenarioRenderEntry9C();
};

typedef char ScenarioRenderEntry9C_size_must_be_0x9c[
    sizeof(ScenarioRenderEntry9C) == 0x9c ? 1 : -1];

struct ScenarioTextEntryDC {
    DesignTextureHandle resource_handle_000;
    CSprite sprite_004;
    std::string text_098;
    unsigned char flag_0b4, flag_0b5, flag_0b6, flag_0b7;
    int value_0b8, value_0bc, value_0c0, value_0c4, value_0c8, value_0cc, value_0d0;
    signed char flag_0d4, flag_0d5, flag_0d6, flag_0d7, flag_0d8, flag_0d9;

    ScenarioTextEntryDC() throw();
    ~ScenarioTextEntryDC();
    void render_dynamic();
    int update_dynamic_state();
};

typedef char ScenarioTextEntryDC_size_must_be_0xdc[
    sizeof(ScenarioTextEntryDC) == 0xdc ? 1 : -1];

class CScenarioData {
public:
    virtual void configure(CInputManager *input);
    void set_effect_color_bytes(
        unsigned char c1, unsigned char c3, unsigned char c5);
    virtual void clear_runtime();
    virtual signed char update();
    virtual void render();

    SystemEffectManager< ::SystemEffectObject> system_effects_004;
    CInputManager *input_064;
    ScenarioEffectOwner194 effect_owner_068;
    ScenarioEffectConfig128 effect_config_1fc;
    int field_324;
    int field_328;
    std::map<std::string, ScenarioTextEntryDC> text_entries_32c;
    std::list<ScenarioRenderEntry9C> render_entries_338;
    std::list<ScenarioRenderEntry9C> render_entries_344;
    std::list<ScenarioRenderEntry9C> render_entries_350;
    CScript script_35c;
    ScenarioResultResource result_resources_390;
    std::string string_4b8;
    std::string string_4d4;
    std::string string_4f0;
    unsigned char state_50c;
    unsigned char state_50d;
    unsigned char state_50e;
    unsigned char state_50f;
    unsigned char state_510;
    unsigned char state_511;
    unsigned char reserved_512[2];
    int field_514;
    int field_518;
    int field_51c;
    int field_520;

    int load_story_page_4583e0(const char *path);
    signed char advance_until_ready_454f10();
    void reset_runtime_state();
    unsigned char select_label(std::string label);
    void trim_render_entries_and_begin_fade_455cd0();
    void rebuild_text(std::string *text);
    void update_list(std::list<ScenarioRenderEntry9C> *entries);
    void install_character(std::string name, std::string text, int slot,
                           int x, int y, unsigned char red,
                           unsigned char green, unsigned char blue);
};

typedef char CScenarioData_size_must_be_0x524[
    sizeof(CScenarioData) == 0x524 ? 1 : -1];
typedef char CScenarioData_map_offset_must_be_0x32c[
    offsetof(CScenarioData, text_entries_32c) == 0x32c ? 1 : -1];
typedef char CScenarioData_script_offset_must_be_0x35c[
    offsetof(CScenarioData, script_35c) == 0x35c ? 1 : -1];
typedef char CScenarioData_result_offset_must_be_0x390[
    offsetof(CScenarioData, result_resources_390) == 0x390 ? 1 : -1];

} // namespace th105
