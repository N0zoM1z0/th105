#include "NetworkUdpPacketPool.hpp"
#include "NetworkWinsockOwner.hpp"
#include "NetworkWinsockStorage.hpp"
#include <winsock2.h>
#include <windows.h>

namespace th105 {

void __stdcall prepare_udp_shutdown(CNetworkUDP *owner)
{
    NetworkUdpPacketStorage storage;
    storage.packet.payload_1c[0] = 0x0b;
    EnterCriticalSection(&owner->endpoint_lock.critical_section_04);
    sendto(owner->socket, reinterpret_cast<const char *>(storage.packet.payload_1c), 1, 0,
           reinterpret_cast<const sockaddr *>(&owner->primary_endpoint), sizeof(owner->primary_endpoint));
    LeaveCriticalSection(&owner->endpoint_lock.critical_section_04);
    for (unsigned int slot = 0; slot < owner->records.size(); ++slot)
        owner->remove_peer(slot);
    owner->connection_state = 1;
}

void CNetworkUDP::shutdown()
{
    if (!running_074)
        return;
    prepare_udp_shutdown(this);
    running_074 = 0;
    SetEvent(send_ready_event);

    connection_worker.wait_for_exit();
    probe_worker.wait_for_exit();

    ::shutdown(socket, 1);
    ::shutdown(socket, 0);
    closesocket(socket);

    send_worker.wait_for_exit();
    receive_worker.wait_for_exit();

    EnterCriticalSection(&g_winsock_runtime_lock.critical_section_04);
    if (g_winsock_refcount > 0) {
        --g_winsock_refcount;
        if (g_winsock_refcount == 0)
            WSACleanup();
    }
    LeaveCriticalSection(&g_winsock_runtime_lock.critical_section_04);
    if (request_data != 0) {
        delete[] request_data;
        request_data = 0;
    }
}

} // namespace th105
