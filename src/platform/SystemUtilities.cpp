#include "input/DirectInputMouseBootstrap.cpp"
#include "SystemUtilities.hpp"

#include <windows.h>
#include <objbase.h>
#include <string.h>
#include <stdlib.h>
#include "platform/SystemUtilities.hpp"

namespace th105 {

int ModulePathText::split_path_components(
    char *full_path,
    char *directory,
    char *filename)
{
    char extension[256];
    if (filename != 0) {
        _splitpath_s(
            full_path, 0, 0, directory, 260, filename, 260,
            extension, sizeof(extension));
        return strcat_s(filename, 260, extension);
    }
    return _splitpath_s(
        full_path, 0, 0, directory, 260, 0, 0, extension, sizeof(extension));
}

void ModulePathText::read_clipboard(char *destination, unsigned int size)
{
    if (destination == 0 || size == 0)
        return;

    OpenClipboard(0);
    HANDLE data = GetClipboardData(CF_TEXT);
    if (data != 0) {
        const char *text = static_cast<const char *>(GlobalLock(data));
        strncpy_s(destination, size, text, size - 1);
        GlobalUnlock(data);
    } else {
        destination[0] = 0;
    }
    CloseClipboard();
}

unsigned char ModulePathText::extra_bytes(unsigned char value)
{
    if (value < 0x81)
        return 0;
    if (value < 0xA0)
        return 1;
    if (value < 0xE0)
        return 0;
    return value < 0xFF;
}

unsigned char __stdcall initialize_direct_input(HWND window, HINSTANCE instance)
{
    if (g_direct_input_backend.direct_input != 0)
        return 1;

    g_direct_input_backend.window_handle = window;
    if (CoCreateInstance(
            CLSID_DirectInput8,
            0,
            CLSCTX_ALL | CLSCTX_REMOTE_SERVER,
            IID_IDirectInput8A,
            &g_direct_input_backend.direct_input) < 0) {
        MessageBoxA(
            static_cast<HWND>(g_direct_input_backend.window_handle),
            direct_input_create_error,
            direct_input_error_title,
            0);
        return 0;
    }

    if (static_cast<IDirectInput8 *>(g_direct_input_backend.direct_input)->vtable->initialize(
            static_cast<IDirectInput8 *>(g_direct_input_backend.direct_input), instance, 0x800) < 0) {
        MessageBoxA(
            static_cast<HWND>(g_direct_input_backend.window_handle),
            direct_input_initialize_error,
            direct_input_error_title,
            0);
        return 0;
    }
    return 1;
}

unsigned char initialize_keyboard_device()
{
    if (g_direct_input_backend.keyboard_device != 0)
        return 1;

    if (static_cast<IDirectInput8 *>(g_direct_input_backend.direct_input)->vtable->create_device(
            static_cast<IDirectInput8 *>(g_direct_input_backend.direct_input),
            &GUID_SysKeyboard,
            reinterpret_cast<IDirectInputDevice8 **>(&g_direct_input_backend.keyboard_device),
            0) < 0) {
        MessageBoxA(
            static_cast<HWND>(g_direct_input_backend.window_handle),
            direct_input_create_keyboard_error,
            direct_input_error_title,
            0);
        return 0;
    }

    if (static_cast<IDirectInputDevice8 *>(g_direct_input_backend.keyboard_device)->vtable->set_data_format(
            static_cast<IDirectInputDevice8 *>(g_direct_input_backend.keyboard_device), &c_dfDIKeyboard) < 0) {
        MessageBoxA(
            static_cast<HWND>(g_direct_input_backend.window_handle),
            direct_input_set_format_error,
            direct_input_error_title,
            0);
        return 0;
    }

    if (static_cast<IDirectInputDevice8 *>(g_direct_input_backend.keyboard_device)
            ->vtable->set_cooperative_level(
                static_cast<IDirectInputDevice8 *>(g_direct_input_backend.keyboard_device),
                static_cast<HWND>(g_direct_input_backend.window_handle), 0x16) < 0) {
        MessageBoxA(
            static_cast<HWND>(g_direct_input_backend.window_handle),
            direct_input_cooperative_error,
            direct_input_error_title,
            0);
        return 0;
    }

    static_cast<IDirectInputDevice8 *>(g_direct_input_backend.keyboard_device)
        ->vtable->acquire(
            static_cast<IDirectInputDevice8 *>(g_direct_input_backend.keyboard_device));
    return 1;
}

} // namespace th105
