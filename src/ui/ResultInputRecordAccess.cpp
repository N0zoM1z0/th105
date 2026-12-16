// The input table at 0x6FCA2C owns actual CInputManagerEx records.
// Its 0x43B300 accessor is VC8 vector::operator[], not authored range policy.
#include "input/MenuInputRuntime.hpp"

template __declspec(noinline) std::vector<CInputManagerEx>::reference
std::vector<CInputManagerEx>::operator[](size_type);
