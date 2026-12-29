#pragma once

#include "engine/CCriticalSection.hpp"

namespace th105 {

extern "C" CCriticalSection g_winsock_runtime_lock;
extern "C" unsigned int g_winsock_refcount;

} // namespace th105

struct WSAData;
namespace th105 {
extern "C" WSAData g_winsock_data;
} // namespace th105
