#include "input/InputManager.hpp"
#include "input/DirectInputShutdown.hpp"

namespace th105 {

DirectInputBackend g_direct_input_backend;

__declspec(noinline) DirectInputBackend::DirectInputBackend()
{
    direct_input = 0;
    keyboard_device = 0;
    mouse_device = 0;
    gamepad_devices.clear();
    gamepad_states.clear();
    gamepad_button_counts.clear();
}

__declspec(noinline) DirectInputBackend::~DirectInputBackend()
{
    shutdown_direct_input();
}

} // namespace th105

template __declspec(noinline) void std::vector<void *>::clear();
template __declspec(noinline) std::vector<void *>::iterator
    std::vector<void *>::erase(std::vector<void *>::iterator, std::vector<void *>::iterator);
template __declspec(noinline) void std::vector<th105::RawGamepadState>::clear();
template __declspec(noinline) std::vector<th105::RawGamepadState>::iterator
    std::vector<th105::RawGamepadState>::erase(std::vector<th105::RawGamepadState>::iterator,
                                               std::vector<th105::RawGamepadState>::iterator);
template __declspec(noinline) void std::vector<int>::clear();
