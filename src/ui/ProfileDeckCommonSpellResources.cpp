#include "ui/CommonSpellResources.hpp"
#include "assets/TextFontOwner.hpp"
#include "ui/Title.hpp"

namespace th105 {

ProfileDeckRefreshFacade g_bootstrap_deck_refresh;

extern TextFontOwner194 g_spell_composite_upload_state;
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
    unsigned int handle;
    g_common_spell_extra_handle = *g_title_resource_manager.load_texture(
        &handle, common_spell_bar_path, 0, 0);

    TextFontConfig128 config;
    config.set_face(profile_ui_effect_label);
    config.colors_100[0] = 255;
    config.colors_100[2] = 255;
    config.colors_100[4] = 255;
    config.colors_100[1] = red;
    config.colors_100[3] = green;
    config.height_108 = 14;
    config.weight_10c = 300;
    config.colors_100[5] = blue;
    config.set_spacing(0, 2);
    config.outline_111 = 1;

    g_spell_composite_upload_state.configure(&config);
    parse_spell_csv_and_build_card_resources(common_spell_name, common_spell_csv_path,
        &g_common_spell_image_handles, &g_common_spell_tree);
    return 1;
}

} // namespace th105
