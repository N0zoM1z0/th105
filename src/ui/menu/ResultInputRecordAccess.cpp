// The table at 0x006FCA2C holds the CInputManagerEx records; 0x0043B300 is
// its vector's operator[].
#include "input/MenuInput.hpp"

template __declspec(noinline) std::vector<CInputManagerEx>::reference
    std::vector<CInputManagerEx>::operator[](size_type);
