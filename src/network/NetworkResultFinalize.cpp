#include "NetworkSessionResultView.hpp"
#include "assets/TextFontOwner.hpp"
#include "engine/Sprite.hpp"
#include "ui/Title.hpp"
#include <string>

extern "C" const char profile_ui_effect_label[];

namespace th105 {

struct NetworkResultFinalizeLayout {
    void *vtable_000;
    char primary_text_004[0x20];
    char secondary_text_024[0x254];
    DesignTextureHandle texture_278;
    CSprite sprite_27c;
    CSprite sprite_310;
};

void NetworkSessionResultView::finalize_result_binding_44dcb0()
{
    NetworkResultFinalizeLayout *layout = reinterpret_cast<NetworkResultFinalizeLayout *>(this);
    TextFontOwner194 text_owner;
    TextFontConfig128 config;
    config.set_face(profile_ui_effect_label);
    config.height_108 = 14;
    config.weight_10c = 300;
    config.set_colors(0xff, 0xff, 0xff, 0xa0, 0xa0, 0xff);
    config.set_spacing(0, 2);
    config.outline_111 = 1;
    text_owner.configure(&config);

    std::string text(layout->primary_text_004);
    text.append("<br><color FF8080>", 18);
    text.append(layout->secondary_text_024);
    text.append("</color>", 8);
    layout->texture_278 = g_title_resource_manager.create_text_texture(
        text.c_str(), &text_owner, 256, 64, 0, 0);
    layout->sprite_27c.set_texture(layout->texture_278, 0, 0, 256, 16);
    layout->sprite_310.set_texture(layout->texture_278, 0, 16, 256, 32);
}

}
