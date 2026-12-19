#pragma once

#include "D3DBackend.hpp"

#include <list>
#include <stddef.h>

namespace th105 {

struct DeviceResetListener;
extern "C" void __stdcall remove_reset_listener(DeviceResetListener *listener);

} // namespace th105
