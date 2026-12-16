#include "NetworkUdpPacketPool.hpp"
#include "NetworkWinsockPeerRemoval.hpp"
#include "NetworkWinsockStorage.hpp"
#include <winsock2.h>
#include <windows.h>

namespace th105 {

void __stdcall prepare_udp_shutdown(NetworkWinsockPeerRemovalView *owner)
{
    NetworkUdpPacketStorage storage;
    storage.packet.payload_1c[0] = 0x0b;
    EnterCriticalSection(&owner->endpoint_lock_0e0.critical_section_04);
    sendto(owner->socket_028, reinterpret_cast<const char *>(storage.packet.payload_1c), 1, 0,
           reinterpret_cast<const sockaddr *>(&owner->endpoint_0c0), 16);
    LeaveCriticalSection(&owner->endpoint_lock_0e0.critical_section_04);
    for (unsigned int slot = 0; slot < owner->records_108.size(); ++slot)
        owner->remove_peer(slot);
    owner->state_144 = 1;
}

void NetworkWinsockPeerRemovalView::shutdown_412fd0()
{
    if (!running_074)
        return;
    prepare_udp_shutdown(this);
    running_074 = 0;
    SetEvent(event_1e0);

    worker_13c.wait_for_exit();
    worker_06c.wait_for_exit();

    shutdown(socket_028, 1);
    shutdown(socket_028, 0);
    closesocket(socket_028);

    worker_05c.wait_for_exit();
    worker_064.wait_for_exit();

    EnterCriticalSection(&g_winsock_runtime_lock.critical_section_04);
    if (g_winsock_refcount > 0) {
        --g_winsock_refcount;
        if (g_winsock_refcount == 0)
            WSACleanup();
    }
    LeaveCriticalSection(&g_winsock_runtime_lock.critical_section_04);
    if (heap_buffer_078 != 0) {
        delete[] heap_buffer_078;
        heap_buffer_078 = 0;
    }
}

} // namespace th105
