#include "NetworkWinsockStorage.hpp"
#include <winsock2.h>
#include <windows.h>
#include "network/transport/NetworkWinsockStorage.hpp"

namespace th105 {

static void __stdcall show_winsock_error(const char *text)
{
    char message[256];
    wsprintfA(message, "Winsock-Error:%05d %s", WSAGetLastError(), text);
    MessageBoxA(0, text, message, 0);
}

extern "C" bool network_winsock_acquire()
{
    EnterCriticalSection(&g_winsock_runtime_lock.native);
    if (g_winsock_refcount == 0) {
        WSAStartup(MAKEWORD(2, 0), &g_winsock_data);
        int error = WSAStartup(MAKEWORD(2, 0), &g_winsock_data);
        if (error != 0) {
            switch (error) {
            case WSASYSNOTREADY:
                show_winsock_error("WSASYSNOTREADY");
                break;
            case WSAVERNOTSUPPORTED:
                show_winsock_error("WSAVERNOTSUPPORTED");
                break;
            case WSAEINPROGRESS:
                show_winsock_error("WSAEINPROGRESS");
                break;
            case WSAEPROCLIM:
                show_winsock_error("WSAEPROCLIM");
                break;
            case WSAEFAULT:
                show_winsock_error("WSAEFAULT");
                break;
            }
            LeaveCriticalSection(&g_winsock_runtime_lock.native);
            return false;
        }
    }
    ++g_winsock_refcount;
    LeaveCriticalSection(&g_winsock_runtime_lock.native);
    return true;
}

extern "C" void network_winsock_release()
{
    EnterCriticalSection(&g_winsock_runtime_lock.native);
    if (g_winsock_refcount > 0) {
        --g_winsock_refcount;
        if (g_winsock_refcount == 0)
            WSACleanup();
    }
    LeaveCriticalSection(&g_winsock_runtime_lock.native);
}

typedef char NetworkWinsockDataSize[sizeof(WSADATA) == 0x190 ? 1 : -1];

} // namespace th105
