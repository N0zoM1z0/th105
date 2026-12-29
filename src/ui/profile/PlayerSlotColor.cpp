#include "assets/TextFontOwner.hpp"
#include "PlayerSlotRecord.hpp"
#include "ui/scene/Title.hpp"
#include "ui/profile/PlayerSlotStorage.hpp"

namespace th105 {

void PlayerSlotRecord::set_name_color(unsigned char red, unsigned char green, unsigned char blue)
{
    TextFontOwner text_owner;
    TextFontConfig config;
    config.set_face(profile_ui_effect_label);
    config.height = 14;
    config.weight = 300;
    config.set_gradient(255, 255, 255, red, green, blue);
    config.set_spacing(0, 2);
    config.outline = 1;
    text_owner.configure(&config);

    g_title_resource_manager.release_title_resource_handle(name_texture);
    name_texture = g_title_resource_manager
                       .create_text_texture(display_name.c_str(), &text_owner, 256, 64, 0, 0)
                       .value;
    name_sprite.set_texture(name_texture, 0, 0, 256, 32);
}

} // namespace th105
