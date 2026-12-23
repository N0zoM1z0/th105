#pragma once
#include "input/DirectInputMouseBootstrap.hpp"

struct HWND__;
struct HINSTANCE__;

namespace th105 {

struct ModulePathText {
    char path[260];
    unsigned char extra_bytes(unsigned char value);
    int split_path_components(char *full_path, char *directory, char *filename);
    // 0x0040D160: copy the clipboard text, at most size - 1 characters.
    void read_clipboard(char *destination, unsigned int size);
};

extern ModulePathText g_module_path_text;

} // namespace th105

struct HINSTANCE__;
struct HWND__;
namespace th105 {
unsigned char __stdcall initialize_direct_input(HWND__ *window, HINSTANCE__ *instance);
unsigned char initialize_keyboard_device();
} // namespace th105
