#pragma once
#include "input/DirectInputFormats.hpp"
#include <stddef.h>
#include <windows.h>

namespace th105 {
struct DirectInput8View;
struct DirectInputDevice8View;
struct DirectInput8VtableView {
    void *slots_00[3];
    long (__stdcall *create_device)(
        DirectInput8View *, const GUID *, DirectInputDevice8View **, void *);
    void *slots_10[3];
    long (__stdcall *initialize)(DirectInput8View *, HINSTANCE, unsigned long);
};
struct DirectInput8View {
    DirectInput8VtableView *vtable;
};

struct DirectInputDevice8VtableView {
    void *slots_00[6];
    long (__stdcall *set_property)(DirectInputDevice8View *, const GUID *, const void *);
    long (__stdcall *acquire)(DirectInputDevice8View *);
    void *slot_20;
    long (__stdcall *get_device_state)(DirectInputDevice8View *, unsigned long, void *);
    void *slot_28;
    long (__stdcall *set_data_format)(DirectInputDevice8View *, const void *);
    void *slot_30;
    long (__stdcall *set_cooperative_level)(
        DirectInputDevice8View *, HWND, unsigned long);
};
struct DirectInputDevice8View {
    DirectInputDevice8VtableView *vtable;

    long acquire() { return vtable->acquire(this); }
    long get_device_state(unsigned long bytes, void *output)
    {
        return vtable->get_device_state(this, bytes, output);
    }
};
typedef char DirectInputDeviceAcquireSlot[
    offsetof(DirectInputDevice8VtableView, acquire) == 0x1c ? 1 : -1];
typedef char DirectInputDeviceGetStateSlot[
    offsetof(DirectInputDevice8VtableView, get_device_state) == 0x24 ? 1 : -1];

// DIMOUSESTATE2 returned by the control thread's get_device_state call.
struct ControlMouseState20 {
    long x, y, wheel;
    unsigned char buttons[8];
};
extern ControlMouseState20 g_control_mouse_state;
typedef char ControlMouseStateSize[sizeof(ControlMouseState20) == 20 ? 1 : -1];

extern const char direct_input_create_error[];
extern const char direct_input_initialize_error[];
extern const char direct_input_error_title[];
extern const char direct_input_create_keyboard_error[];
extern const char direct_input_set_format_error[];
extern const char direct_input_cooperative_error[];
extern const char direct_input_create_mouse_error[];

extern const char direct_input_property_error[];
} // namespace th105
