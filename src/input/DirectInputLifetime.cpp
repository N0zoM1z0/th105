#include "input/InputManager.hpp"

namespace th105 {

void shutdown_direct_input();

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
template __declspec(noinline) void std::vector<th105::RawGamepadState>::clear();
template __declspec(noinline) void std::vector<int>::clear();
