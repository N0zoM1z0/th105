// Ordinary-ABI entries reached by the DirectInput state vector growth path.
#include "input/InputManager.hpp"

typedef std::vector<th105::RawGamepadState> RawGamepadStates;

template unsigned int RawGamepadStates::size() const;
template void RawGamepadStates::_Xlen();
