#pragma once
#include "input/DirectInputFormats.hpp"
#include <stddef.h>
#include <windows.h>
#include "input/DirectInputStartupData.hpp"

namespace th105 {
struct IDirectInput8;
struct IDirectInputDevice8;
struct IDirectInput8Vtbl {
    void *leading_methods[3];
    long(__stdcall *create_device)(IDirectInput8 *, const GUID *, IDirectInputDevice8 **, void *);
    void *enumeration_methods[3];
    long(__stdcall *initialize)(IDirectInput8 *, HINSTANCE, unsigned long);
};
struct IDirectInput8 {
    IDirectInput8Vtbl *vtable;
};

struct IDirectInputDevice8Vtbl {
    void *leading_methods[6];
    long(__stdcall *set_property)(IDirectInputDevice8 *, const GUID *, const void *);
    long(__stdcall *acquire)(IDirectInputDevice8 *);
    void *unacquire;
    long(__stdcall *get_device_state)(IDirectInputDevice8 *, unsigned long, void *);
    void *get_device_data;
    long(__stdcall *set_data_format)(IDirectInputDevice8 *, const void *);
    void *set_event_notification;
    long(__stdcall *set_cooperative_level)(IDirectInputDevice8 *, HWND, unsigned long);
};
struct IDirectInputDevice8 {
    IDirectInputDevice8Vtbl *vtable;

    long acquire() { return vtable->acquire(this); }
    long get_device_state(unsigned long bytes, void *output)
    {
        return vtable->get_device_state(this, bytes, output);
    }
};
typedef char
    DirectInputDeviceAcquireSlot[offsetof(IDirectInputDevice8Vtbl, acquire) == 0x1c ? 1 : -1];
typedef char
    DirectInputDeviceGetStateSlot[offsetof(IDirectInputDevice8Vtbl, get_device_state) == 0x24 ? 1
                                                                                              : -1];

// DIMOUSESTATE2 returned by the control thread's get_device_state call.
struct ControlMouseState {
    long x, y, wheel;
    unsigned char buttons[8];
};
extern ControlMouseState g_control_mouse_state;
typedef char ControlMouseStateSize[sizeof(ControlMouseState) == 20 ? 1 : -1];

extern const char direct_input_create_error[];
extern const char direct_input_initialize_error[];
extern const char direct_input_create_keyboard_error[];
extern const char direct_input_set_format_error[];
extern const char direct_input_cooperative_error[];
extern const char direct_input_create_mouse_error[];

extern const char direct_input_property_error[];
} // namespace th105
