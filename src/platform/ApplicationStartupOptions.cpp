#include "ApplicationStartupOptions.hpp"

namespace th105 {
ApplicationStartupOptions::ApplicationStartupOptions()
{
    window_00 = 0;
    instance_04 = 0;
    graphics_option_08 = 0;
    graphics_option_0c = 0;
    cursor_visible = true;
    graphics_enabled = true;
    input_enabled = true;
    audio_enabled = true;
    ime_enabled = false;
    graphics_flag = false;
    flag_26 = false;
    flag_27 = false;
    audio_option.value = 0;
    initial_state = 0;
    application_callbacks = 0;
    secondary_callbacks = 0;
}
} // namespace th105
