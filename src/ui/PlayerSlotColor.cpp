#include "assets/TextFontOwner.hpp"
#include "PlayerSlotRecord.hpp"
#include "Title.hpp"

extern "C" const char profile_ui_effect_label[];

namespace th105 {

void PlayerSlotRecord::set_profile_color(
    unsigned char red,
    unsigned char green,
    unsigned char blue)
{
    TextFontOwner194 text_owner;
    TextFontConfig128 config;
    config.set_face(profile_ui_effect_label);
    config.height_108 = 14;
    config.weight_10c = 300;
    config.set_colors(255, 255, 255, red, green, blue);
    config.set_spacing(0, 2);
    config.outline_111 = 1;
    text_owner.configure(&config);

    g_title_resource_manager.release_title_resource_handle(texture_000);
    texture_000 = g_title_resource_manager.create_text_texture(
        string_0b4.c_str(), &text_owner, 256, 64, 0, 0).value;
    sprite_004.set_texture(texture_000, 0, 0, 256, 32);
}

} // namespace th105
