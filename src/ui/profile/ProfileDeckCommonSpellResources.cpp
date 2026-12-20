#include "ui/CommonSpellResources.hpp"
#include "assets/TextFontOwner.hpp"
#include "ui/scene/Title.hpp"

namespace th105 {

ProfileDeckRefreshFacade g_bootstrap_deck_refresh;

extern "C" const char profile_ui_effect_label[];
extern "C" const char common_spell_bar_path[];
extern "C" const char common_spell_name[];
extern "C" const char common_spell_csv_path[];

void ProfileDeckRefreshFacade::clear_common_resources()
{
    SpellTextureHandles &handles = g_common_spell_image_handles;
    for (SpellTextureHandles::iterator it = handles.begin(); it != handles.end(); ++it)
        g_title_resource_manager.release_title_resource_handle(*it);
    handles.clear();
    g_title_resource_manager.release_title_resource_handle(g_common_spell_extra_handle);
    g_common_spell_tree.clear();
}

unsigned char ProfileDeckRefreshFacade::reload_common_resources(
    unsigned char red, unsigned char green, unsigned char blue)
{
    g_common_spell_extra_handle = g_title_resource_manager.load_texture(common_spell_bar_path, 0, 0);

    TextFontConfig128 config;
    config.set_face(profile_ui_effect_label);
    config.gradient.top_red = 255;
    config.gradient.top_green = 255;
    config.gradient.top_blue = 255;
    config.gradient.bottom_red = red;
    config.gradient.bottom_green = green;
    config.height = 14;
    config.weight = 300;
    config.gradient.bottom_blue = blue;
    config.set_spacing(0, 2);
    config.outline = 1;

    g_spell_name_atlas_font.configure(&config);
    parse_spell_csv_and_build_card_resources(common_spell_name, common_spell_csv_path,
        &g_common_spell_image_handles, &g_common_spell_tree);
    return 1;
}

} // namespace th105
