#include "ProfileMenu.hpp"
#include "ProfileMenuControllerRuntime.hpp"

namespace th105 {

void ProfileEditor168::initialize(void *records, int record_limit)
{
    source = records;
    record_limit_164 = record_limit;
    // 1.06a publishes the limit into the IME controller's maximum length
    // (0x00702B80 +0xA08), which the text-entry helpers clamp against.
    g_profile_menu_controller.max_text_bytes = record_limit;
    if (record_limit >= 1023)
        g_profile_menu_controller.max_text_bytes = 1023;

    unsigned char *record = static_cast<unsigned char *>(source);
    width = *reinterpret_cast<int *>(record + 0x114);
    record += 0x0c;
    x_158 = *reinterpret_cast<int *>(record + 0x118) + record[0x111];
    y_15c = *reinterpret_cast<int *>(record + 0x11c) + record[0x111];
    caret_blink_tick = 0;
}

} // namespace th105
