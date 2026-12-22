#include "PlayerSlotRecord.hpp"
// JP1.06a CProfileDeckEdit constructor, using CSprite/CTile and signed number bindings.
#include "ui/menu/Menu.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/GuideOverlay.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/design/DesignBaseLifetime.hpp"
#include "ui/profile/ProfileDeckEdit.hpp"
#include "ui/profile/ProfileUiFont.hpp"
#ifndef TH105_DESIGN_LOOKUP_ELSEWHERE
#include "ui/design/DesignObjectLookup.cpp"
#endif
#include "ui/profile/ProfileDeckResourceLifetime.hpp"
#include "ui/CommonSpellResources.hpp"
#include "battle/animation/EffectSprite.hpp"
#include "ui/design/Tile.hpp"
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

#define FIND_DECK_DESIGN(index,id) design.find_object(&objects[index],id)

CProfileDeckEdit::CProfileDeckEdit(
    PlayerSlotRecord *player, int character, CSprite *stand)
    : description_texture(0), unread_constructor_value(0), digit_atlas_texture(0), character_name_texture(0)
{
    edited_profile = player;
    character_id = character;
    character_stand = stand;

    char path[260];
    wsprintfA(path, deck_name_path_format, character_key_to_name(character));
    unsigned width, height;
    {
        unsigned result;
        character_name_texture = DesignTextureHandle(
            *g_title_resource_manager.load_texture(&result, path, &width, &height));
    }
    character_name_sprite.set_texture(character_name_texture, 0, 0, width, height);

    TextFontConfig config;
    strcpy_s(config.face_name, 256, profile_ui_effect_label);
    config.height = 14;
    config.weight = 300;
    config.gradient.top_red = 255;
    config.gradient.top_green = 255;
    config.gradient.top_blue = 255;
    config.gradient.bottom_red = 128;
    config.gradient.bottom_green = 128;
    config.gradient.bottom_blue = 255;
    config.spacing_x = 0;
    config.spacing_y = 2;
    config.outline = 1;
    config.wrap = 1;
    g_profile_ui_font.configure(&config);

    std::string digits;
    char text[1024];
    for (int i = 0; i < 10; ++i) {
        wsprintfA(text, deck_digit_text_format, i, i, i, i);
        digits.append(text, strlen(text));
    }
    digits.append(deck_disabled_text, sizeof(deck_disabled_text)-1);
    digit_atlas_texture = g_title_resource_manager.create_text_texture(
        digits.c_str(), &g_profile_ui_font, 256, 256, 0, 0).value;
    card_count_digits.set_texture(digit_atlas_texture, 0, 0, 21, 16);

    design.load(deck_design_path);
    design.bind_object_alt(&objects[0], 100);
    design.bind_object_alt(&objects[1], 106);
    design.bind_object_alt(&objects[2], 121);
    design.bind_object_alt(&objects[3], 141);
    for (int i = 1; i < 4; ++i)
        objects[i]->enabled = true;
    FIND_DECK_DESIGN(5, 124);
    FIND_DECK_DESIGN(6, 123);
    for (int i = 0; i < 5; ++i)
        design.bind_object_alt(&objects[12+i], 200+i);
    for (int i = 0; i < FILTER_PAGE_COUNT; ++i)
        design.bind_object_alt(&objects[FIRST_FILTER_MARK_SLOT + i], 101+i);
    FIND_DECK_DESIGN(17, 130);
    static_cast<CDesignNumber *>(objects[17])->number.bind_value(&displayed_card_cost);
    objects[17]->enabled = true;
    FIND_DECK_DESIGN(18, 1002);
    objects[18]->enabled = true;
    static_cast<CDesignNumber *>(objects[18])->number.bind_value(&draft_card_count);
    FIND_DECK_DESIGN(19, 1001);
    static_cast<CDesignNumber *>(objects[19])->number.bind_value(&draft_card_count);

    ProfileDeckRefreshFacade refresh;
    refresh.clear_common_resources();
    refresh.reload_common_resources(96, 96, 255);
    resources.load_character_card_resources(character_id, 0, 1);
    local_tree = &resources.local_records;
    common_tree = &g_common_spell_tree;
    result_open = 0;
    save_prompt_open = 0;
    editing_card_count = 0;
    filter_page = FILTER_ALL_CARDS;
    select_filter(FILTER_ALL_CARDS);
    draft_card_count = 0;
    import_deck_counts(*edited_profile->saved_deck(0, character_id));
    show_record(&filtered_cards[0]->second);
    CInputManager *input = g_active_menu_input;
    if (input) {
        filter_cursor.input_counter = &input->hold.horizontal;
    } else {
        filter_cursor.input_counter = 0;
    }
    filter_cursor.selection = FILTER_ALL_CARDS;
    filter_cursor.window_start = 0;
    filter_cursor.item_count = FILTER_PAGE_COUNT;
    filter_cursor.page_size = 0;
    guides[0].load(13);
    guides[1].load(14);
    guides[2].load(2);
    guides[3].load(10);
}
}
