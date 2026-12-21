#include "ProfileMenu.hpp"
#include "ProfileMenuControllerRuntime.hpp"
#include "assets/TextFontOwner.hpp"

namespace th105 {

void ProfileEditor168::initialize(TextFontOwner194 *text_font, int byte_limit)
{
    font = text_font;
    configured_byte_limit = byte_limit;
    g_profile_menu_controller.max_text_bytes = byte_limit;
    if (byte_limit >= 1023)
        g_profile_menu_controller.max_text_bytes = 1023;

    // VC8 keeps the nested settings base only for the byte cursor. Direct
    // member access folds it into the displacements at 0x00427C00.
    const unsigned char *settings = reinterpret_cast<const unsigned char *>(font);
    cell_size = *reinterpret_cast<const int *>(settings +
        offsetof(TextFontOwner194, config) + offsetof(TextFontConfig128, height));
    settings += offsetof(TextFontOwner194, config);
    atlas_x = *reinterpret_cast<const int *>(settings + offsetof(TextFontConfig128, origin_x))
        + settings[offsetof(TextFontConfig128, outline)];
    atlas_y = *reinterpret_cast<const int *>(settings + offsetof(TextFontConfig128, origin_y))
        + settings[offsetof(TextFontConfig128, outline)];
    caret_blink_tick = 0;
}

} // namespace th105
