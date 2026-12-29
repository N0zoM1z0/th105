#pragma once

#include <guiddef.h>

struct HINSTANCE__;
struct HWND__;
namespace th105 {
extern const char control_fps_format[];
extern const char control_fps_prefix[];
extern HINSTANCE__ *g_bootstrap_instance;
extern HWND__ *g_main_window;
extern const char graphics_create_error[];
extern const char graphics_device_error[];
extern const char graphics_display_error[];
extern const char graphics_error_title[];
extern const char sound_buffer_error[];
extern const GUID sound_class_id;
extern const char sound_cooperative_error[];
extern const char sound_create_error[];
extern const char sound_error_title[];
extern const char sound_initialize_error[];
extern const GUID sound_interface_id;
extern const char sound_listener_error[];
extern const GUID sound_listener_id;
extern const char startup_error_message[];
extern const char startup_error_title[];
extern const char startup_icon_name[];
extern const char startup_mutex_name[];
extern const char startup_package_a[];
extern const char startup_package_b[];
extern const char startup_package_c[];
extern const char startup_title_format[];
extern const char startup_window_class[];
extern const char startup_window_title[];
} // namespace th105
