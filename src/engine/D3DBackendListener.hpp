#pragma once

#include "D3DBackend.hpp"

#include <list>
#include <stddef.h>

namespace th105 {

struct IRestore;
extern "C" void __stdcall remove_reset_listener(IRestore *listener);

} // namespace th105
