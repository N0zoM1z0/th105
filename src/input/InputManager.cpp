#include "InputManager.hpp"
#include "input/InputManager.hpp"

namespace th105 {

namespace {

// The vector's members, read directly: size() and operator[] compile
// differently here.
struct RawGamepadStateVectorLayout {
    unsigned int allocator_state;
    RawGamepadState *begin;
    RawGamepadState *end;
    RawGamepadState *capacity;
};

} // namespace

bool DirectInputBackend::is_raw_key_down(unsigned char scan_code) const
{
    return (raw_keyboard_state[scan_code] & 0x80) != 0;
}

RawGamepadState *DirectInputBackend::get_gamepad_state(int index)
{
    if (index < 0 || index >= gamepad_count)
        return 0;

    DirectInputBackend *backend = this;
    RawGamepadStateVectorLayout *states =
        reinterpret_cast<RawGamepadStateVectorLayout *>(&backend->gamepad_states);
    RawGamepadState *begin = states->begin;
    unsigned int size = 0;
    if (begin != 0)
        size = states->end - begin;
    if (begin == 0 || index >= size)
        _invalid_parameter_noinfo();
    return states->begin + index;
}

int DirectInputBackend::get_gamepad_button_count(int index)
{
    if (index < 0 || index >= gamepad_count)
        return 0;
    return gamepad_button_counts[index];
}

} // namespace th105

void CInputManager::reset_counters()
{
    hold.horizontal = 0;
    hold.vertical = 0;
    hold.buttons[th105::InputButtonA] = 0;
    hold.buttons[th105::InputButtonB] = 0;
    hold.buttons[th105::InputButtonC] = 0;
    hold.buttons[th105::InputButtonD] = 0;
    hold.buttons[th105::InputButtonAB] = 0;
    hold.buttons[th105::InputButtonBC] = 0;
    hold.buttons[th105::InputButtonStart] = 0;
    hold.buttons[th105::InputButton7] = 0;
}

namespace th105 {

namespace {

struct DirectInputPollDevice;
struct DirectInputPollVtable {
    void *property_prefix_methods[6];
    long (__stdcall *set_property)(DirectInputPollDevice *, const void *, const void *);
    long (__stdcall *acquire)(DirectInputPollDevice *);
    void *unacquire;
    long (__stdcall *get_device_state)(DirectInputPollDevice *, unsigned int, void *);
    void *middle_methods[15];
    long (__stdcall *poll)(DirectInputPollDevice *);
};
struct DirectInputPollDevice {
    DirectInputPollVtable *vtable;
};

} // namespace

void poll_direct_input_gamepads()
{
    if (g_direct_input_backend.direct_input == 0)
        return;

    for (int index = 0; index < g_direct_input_backend.gamepad_count; ++index) {
        if (g_direct_input_backend.gamepad_devices[index] == 0)
            continue;

        DirectInputPollDevice *device = static_cast<DirectInputPollDevice *>(
            g_direct_input_backend.gamepad_devices[index]);
        if (device->vtable->poll(device) < 0) {
            device = static_cast<DirectInputPollDevice *>(
                g_direct_input_backend.gamepad_devices[index]);
            device->vtable->acquire(device);
        }

        device = static_cast<DirectInputPollDevice *>(
            g_direct_input_backend.gamepad_devices[index]);
        device->vtable->get_device_state(
            device,
            sizeof(RawGamepadState),
            &g_direct_input_backend.gamepad_states[index]);
    }
}

struct DIDEVICEOBJECTINSTANCE {
    unsigned char guid_and_offset[24];
    unsigned int type;
};

struct DirectInputRangeProperty {
    unsigned int size;
    unsigned int header_size;
    unsigned int object;
    unsigned int how;
    int minimum;
    int maximum;
};

int __stdcall configure_gamepad_axis(
    const DIDEVICEOBJECTINSTANCE *object, void *)
{
    DirectInputRangeProperty property;
    property.object = object->type;
    property.size = sizeof(property);
    property.header_size = 16;
    property.how = 2;
    property.minimum = -1000;
    property.maximum = 1000;

    DirectInputPollDevice *device = static_cast<DirectInputPollDevice *>(
        *(g_direct_input_backend.gamepad_devices.end() - 1));
    return device->vtable->set_property(
               device, reinterpret_cast<const void *>(4), &property) >= 0;
}

} // namespace th105
