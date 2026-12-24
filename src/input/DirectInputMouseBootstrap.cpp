#include "input/DirectInputInterfaces.hpp"
#include "input/InputManager.hpp"
#include "input/DirectInputMouseBootstrap.hpp"

namespace th105 {

int report_direct_input_error(const char *message)
{
    return MessageBoxA(static_cast<HWND>(g_direct_input_backend.window_handle), message,
                       direct_input_error_title, 0);
}

struct MouseErrorMessages {
    const char *create;
    const char *format;
    const char *cooperative;
    const char *property;
};

// The SetProperty failure calls the shared reporter out of line.
#pragma inline_depth(0)
bool initialize_mouse_device()
{
    const MouseErrorMessages errors = {direct_input_create_mouse_error,
                                       direct_input_set_format_error,
                                       direct_input_cooperative_error, direct_input_property_error};
    if (g_direct_input_backend.mouse_device != 0)
        return true;

    if (static_cast<IDirectInput8 *>(g_direct_input_backend.direct_input)
            ->vtable->create_device(
                static_cast<IDirectInput8 *>(g_direct_input_backend.direct_input), &GUID_SysMouse,
                reinterpret_cast<IDirectInputDevice8 **>(&g_direct_input_backend.mouse_device),
                0) < 0) {
        MessageBoxA(static_cast<HWND>(g_direct_input_backend.window_handle), errors.create,
                    direct_input_error_title, 0);
        return false;
    }

    if (static_cast<IDirectInputDevice8 *>(g_direct_input_backend.mouse_device)
            ->vtable->set_data_format(
                static_cast<IDirectInputDevice8 *>(g_direct_input_backend.mouse_device),
                &c_dfDIMouse2) < 0) {
        MessageBoxA(static_cast<HWND>(g_direct_input_backend.window_handle), errors.format,
                    direct_input_error_title, 0);
        return false;
    }

    if (static_cast<IDirectInputDevice8 *>(g_direct_input_backend.mouse_device)
            ->vtable->set_cooperative_level(
                static_cast<IDirectInputDevice8 *>(g_direct_input_backend.mouse_device),
                static_cast<HWND>(g_direct_input_backend.window_handle), 6) < 0) {
        MessageBoxA(static_cast<HWND>(g_direct_input_backend.window_handle), errors.cooperative,
                    direct_input_error_title, 0);
        return false;
    }

    unsigned int property[5];
    property[0] = 20;
    property[1] = 16;
    property[2] = 0;
    property[3] = 0;
    property[4] = 1;
    if (static_cast<IDirectInputDevice8 *>(g_direct_input_backend.mouse_device)
            ->vtable->set_property(
                static_cast<IDirectInputDevice8 *>(g_direct_input_backend.mouse_device),
                reinterpret_cast<const GUID *>(2), property) < 0) {
        report_direct_input_error(errors.property);
        return false;
    }

    static_cast<IDirectInputDevice8 *>(g_direct_input_backend.mouse_device)
        ->vtable->acquire(static_cast<IDirectInputDevice8 *>(g_direct_input_backend.mouse_device));
    return true;
}
#pragma inline_depth()

} // namespace th105
