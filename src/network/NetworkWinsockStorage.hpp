#pragma once

#include "engine/CriticalSectionWrapper.hpp"

namespace th105 {

extern "C" CriticalSectionWrapper g_winsock_runtime_lock;
extern "C" unsigned int g_winsock_refcount;

} // namespace th105
