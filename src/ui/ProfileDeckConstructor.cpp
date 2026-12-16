#include "PlayerSlotRecord.hpp"
// JP1.06a CProfileDeckEdit constructor, using CSprite/CTile and signed number bindings.
#include "ui/Menu.hpp"
#include "ui/Title.hpp"
#include "ui/GuideOverlay.hpp"
#include "ui/DesignObjects.hpp"
#include "ui/DesignBaseLifetime.hpp"
#include "ui/ProfileDeckEdit.hpp"
#include "ui/ProfileUiFont.hpp"
#ifndef TH105_DESIGN_LOOKUP_ELSEWHERE
#include "ui/DesignObjectLookup.cpp"
#endif
#include "ui/ProfileDeckResourceLifetime.hpp"
#include "ui/CommonSpellResources.hpp"
#include "battle/EffectSprite.hpp"
#include "ui/Tile.hpp"
#include "assets/TextFontOwner.hpp"
#include "input/InputManager.hpp"
#include <string>
#include <string.h>

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *, const char *, ...);
extern "C" th105::CInputManager *g_active_menu_input;
extern "C" const char deck_name_path_format[] = "data/profile/deck2/name/%s.bmp";
extern "C" const char deck_digit_text_format[] = "%d  <color FF8080>%d</color>  /%d <color FF8080>/%d</color><br>";
extern "C" const char deck_design_path[] = "data/profile/deck2/deck2.dat";
extern "C" const char profile_ui_effect_label[];
extern "C" const char deck_disabled_text[39] =
    "<color 808080>\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48</color>";

namespace th105 {
const char *__cdecl character_key_to_name(int);

#define FIND_DECK_DESIGN(index,id) design_10.find_object(&objects_44[index],id)

CProfileDeckEdit::CProfileDeckEdit(
    PlayerSlotRecord *player, int character, CSprite *stand)
    : texture_94(0), field_12c(0), texture_258(0), texture_300(0)
{
    player_04 = player;
    character_08 = character;
    stand_0c = stand;

    char path[260];
    wsprintfA(path, deck_name_path_format, character_key_to_name(character));
    unsigned width, height;
    texture_300 = g_title_resource_manager.load_texture(path, &width, &height);
    sprite_304.set_texture(texture_300, 0, 0, width, height);

    TextFontConfig128 config;
    strcpy_s(config.face_000, 256, profile_ui_effect_label);
    config.height_108 = 14;
    config.weight_10c = 300;
    config.colors_100[0] = 255;
    config.colors_100[2] = 255;
    config.colors_100[4] = 255;
    config.colors_100[1] = 128;
    config.colors_100[3] = 128;
    config.colors_100[5] = 255;
    config.spacing_x_120 = 0;
    config.spacing_y_124 = 2;
    config.outline_111 = 1;
    config.wrap_112 = 1;
    profile_editor_records.configure(&config);

    std::string digits;
    char text[1024];
    for (int i = 0; i < 10; ++i) {
        wsprintfA(text, deck_digit_text_format, i, i, i, i);
        digits.append(text, strlen(text));
    }
    digits.append(deck_disabled_text, sizeof(deck_disabled_text)-1);
    texture_258 = g_title_resource_manager.create_text_texture(
        digits.c_str(), &profile_editor_records, 256, 256, 0, 0).value;
    tile_25c.set_texture(texture_258, 0, 0, 21, 16);

    design_10.load(deck_design_path);
    design_10.bind_object_alt(&objects_44[0], 100);
    design_10.bind_object_alt(&objects_44[1], 106);
    design_10.bind_object_alt(&objects_44[2], 121);
    design_10.bind_object_alt(&objects_44[3], 141);
    for (int i = 1; i < 4; ++i)
        objects_44[i]->enabled = true;
    FIND_DECK_DESIGN(5, 124);
    FIND_DECK_DESIGN(6, 123);
    for (int i = 0; i < 5; ++i)
        design_10.bind_object_alt(&objects_44[12+i], 200+i);
    for (int i = 0; i < 5; ++i)
        design_10.bind_object_alt(&objects_44[7+i], 101+i);
    FIND_DECK_DESIGN(17, 130);
    reinterpret_cast<CDesignNumber *>(objects_44[17])->number_18.bind_value(&color_3e0);
    objects_44[17]->enabled = true;
    FIND_DECK_DESIGN(18, 1002);
    objects_44[18]->enabled = true;
    reinterpret_cast<CDesignNumber *>(objects_44[18])->number_18.bind_value(&total_3e1);
    FIND_DECK_DESIGN(19, 1001);
    reinterpret_cast<CDesignNumber *>(objects_44[19])->number_18.bind_value(&total_3e1);

    ProfileDeckRefreshFacade refresh;
    refresh.clear_common_resources();
    refresh.reload_common_resources(96, 96, 255);
    resources_398.load_spell_csv_via_32e20(character_08, 0, 1);
    local_tree_3b8 = &resources_398.tree_14;
    common_tree_3bc = reinterpret_cast<SpellRecordMap *>(&g_common_spell_tree);
    flags_40c[1] = 0;
    flags_40c[2] = 0;
    flags_40c[3] = 0;
    flags_40c[0] = 0;
    select_filter(0);
    total_3e1 = 0;
    import_deck_counts(*reinterpret_cast<std::deque<short> *>(
        reinterpret_cast<PlayerSlotRecord *>(player_04)->copy_deck(0, character_08)));
    show_record(&filtered_3cc[0]->second);
    CInputManager *input = g_active_menu_input;
    if (input) {
        cursor_3f8.input_counter = &input->hold.horizontal;
    } else {
        cursor_3f8.input_counter = 0;
    }
    cursor_3f8.selection = 0;
    cursor_3f8.window_start = 0;
    cursor_3f8.item_count = 5;
    cursor_3f8.page_size = 0;
    guides_410[0].load(13);
    guides_410[1].load(14);
    guides_410[2].load(2);
    guides_410[3].load(10);
}
}
