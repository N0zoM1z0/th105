#include "NetworkOwners.hpp"
#include "assets/TextFontOwner.hpp"
#include "engine/Sprite.hpp"
#include "ui/scene/Title.hpp"
#include <string>

extern "C" const char profile_ui_effect_label[];

namespace th105 {

// Both players' names, the peer's in red, on one 256x64 text texture.
void CNetworkBase::create_name_texture()
{
    TextFontOwner194 text_owner;
    TextFontConfig128 config;
    config.set_face(profile_ui_effect_label);
    config.height_108 = 14;
    config.weight = 300;
    config.set_colors(0xff, 0xff, 0xff, 0xa0, 0xa0, 0xff);
    config.set_spacing(0, 2);
    config.outline = 1;
    text_owner.configure(&config);

    std::string text(profile.names[0]);
    text.append("<br><color FF8080>", 18);
    text.append(profile.names[1]);
    text.append("</color>", 8);
    texture = g_title_resource_manager.create_text_texture(
        text.c_str(), &text_owner, 256, 64, 0, 0);
    sprites[0].set_texture(texture, 0, 0, 256, 16);
    sprites[1].set_texture(texture, 0, 16, 256, 32);
}

}
