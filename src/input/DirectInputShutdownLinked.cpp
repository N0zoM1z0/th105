// DirectInput shutdown; the three vector clears stay out of line.
#include <vector>
#include "input/InputManager.hpp"
extern template void std::vector<void *>::clear();
extern template void std::vector<th105::RawGamepadState>::clear();
extern template void std::vector<int>::clear();
#include "DirectInputShutdown.cpp"
