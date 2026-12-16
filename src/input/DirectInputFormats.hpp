#pragma once

struct _GUID;

namespace th105 {

// Data exported by the SDK libraries, including their object-format tables.
struct DirectInputDataFormat {
    unsigned long size;
    unsigned long object_size;
    unsigned long flags;
    unsigned long data_size;
    unsigned long object_count;
    const void *objects;
};

typedef char DirectInputDataFormatExtent[sizeof(DirectInputDataFormat) == 24 ? 1 : -1];

extern "C" {
extern const _GUID CLSID_DirectInput8;
extern const _GUID IID_IDirectInput8A;
extern const _GUID GUID_SysKeyboard;
extern const _GUID GUID_SysMouse;
extern const DirectInputDataFormat c_dfDIKeyboard;
extern const DirectInputDataFormat c_dfDIMouse2;
extern const DirectInputDataFormat c_dfDIJoystick;
}

} // namespace th105
