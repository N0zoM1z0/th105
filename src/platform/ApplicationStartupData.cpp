#include "platform/SystemUtilities.hpp"
#include "assets/PaletteData.hpp"
#include "audio/DirectSound.hpp"
#include "input/DirectInputInterfaces.hpp"
#include "platform/ApplicationStartupData.hpp"

namespace th105 {

// The Japanese executable passes these CP932 strings to the ANSI Win32 APIs.
extern const char startup_mutex_name[] = "\x93\x8c\x95\xfb\x94\xea\x91\x7a\x93\x56";
extern const char startup_icon_name[] = "IDI_ICON";
extern const char startup_window_class[] = "th105_106a";
extern const char startup_window_title[] = "\x93\x8c\x95\xfb\x94\xea\x91\x7a\x93\x56"
                                           " Ver1.06a";
extern const char startup_title_format[] = "%s";
extern const char startup_package_b[] = "th105b.dat";
extern const char startup_package_a[] = "th105a.dat";
extern const char startup_package_c[] = "th105c.dat";
extern const char startup_error_message[] = "\x8f\x89\x8a\xfa\x89\xbb\x8e\xb8\x94\x73";
extern const char startup_error_title[] = "Error";

extern const char control_fps_prefix[] = "";
extern const char control_fps_format[] = "%s    Game:%dFPS    Draw:%d+%dFPS";

extern const char graphics_error_title[] = "DirectX-Error";
extern const char graphics_create_error[] = "D3D"
                                            "\x83\x49\x83\x75\x83\x57\x83\x46\x83\x4e\x83\x67"
                                            "\x82\xcc\x8d\xec\x90\xac\x82\xc9\x8e\xb8\x94\x73";
extern const char graphics_display_error[] =
    "\x83\x66\x83\x42\x83\x58\x83\x76\x83\x8c\x83\x43\x83\x82\x81\x5b\x83\x68"
    "\x82\xcc\x8e\xe6\x93\xbe\x82\xc9\x8e\xb8\x94\x73";
extern const char graphics_device_error[] = "D3D"
                                            "\x83\x66\x83\x6f\x83\x43\x83\x58"
                                            "\x82\xcc\x8d\xec\x90\xac\x82\xc9\x8e\xb8\x94\x73";

extern const char sound_error_title[] = "DSound-Error";
extern const char sound_create_error[] = "DirectSound"
                                         "\x83\x49\x83\x75\x83\x57\x83\x46\x83\x4e\x83\x67"
                                         "\x82\xcc\x8d\xec\x90\xac\x82\xc9\x8e\xb8\x94\x73";
extern const char sound_initialize_error[] =
    "DirectSound"
    "\x83\x49\x83\x75\x83\x57\x83\x46\x83\x4e\x83\x67"
    "\x82\xcc\x8f\x89\x8a\xfa\x89\xbb\x82\xc9\x8e\xb8\x94\x73";
extern const char sound_cooperative_error[] =
    "\x8b\xa6\x92\xb2\x83\x8c\x83\x78\x83\x8b\x82\xcc\x90\xdd\x92\xe8"
    "\x82\xc9\x8e\xb8\x94\x73";
extern const char sound_buffer_error[] =
    "\x83\x76\x83\x89\x83\x43\x83\x7d\x83\x8a\x83\x54\x83\x45\x83\x93\x83\x68"
    "\x83\x6f\x83\x62\x83\x74\x83\x40\x82\xcc\x90\xb6\x90\xac\x82\xc9\x8e\xb8\x94\x73";
extern const char sound_listener_error[] =
    "\x83\x8a\x83\x58\x83\x69\x82\xcc\x90\xb6\x90\xac\x82\xc9\x8e\xb8\x94\x73";

extern const GUID sound_class_id = {
    0x3901cc3f, 0x84b5, 0x4fa4, {0xba, 0x35, 0xaa, 0x81, 0x72, 0xb8, 0xa0, 0x9b}};
extern const GUID sound_interface_id = {
    0xc50a7e93, 0xf395, 0x4834, {0x9e, 0xf6, 0x7f, 0xa9, 0x9d, 0xe5, 0x09, 0x66}};
extern const GUID sound_listener_id = {
    0x279afa84, 0x4981, 0x11ce, {0xa5, 0x21, 0x00, 0x20, 0xaf, 0x0b, 0xe5, 0x60}};

ModulePathText g_module_path_text;
HWND__ *g_main_window;
HINSTANCE__ *g_bootstrap_instance;
PaletteDecodeMode g_bootstrap_mode;
ControlMouseState g_control_mouse_state;

} // namespace th105
