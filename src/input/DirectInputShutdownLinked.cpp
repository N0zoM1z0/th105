// LTCG context for DirectInput shutdown. The three vector clears are out of
// line at 0x0040DC40, 0x0040DC80 and 0x0040DD60.
#include <vector>
#include "input/InputManager.hpp"
extern template void std::vector<void *>::clear();
extern template void std::vector<th105::RawGamepadState>::clear();
extern template void std::vector<int>::clear();
#include "DirectInputShutdown.cpp"
