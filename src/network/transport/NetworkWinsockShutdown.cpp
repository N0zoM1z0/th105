#include "network/NetworkProtocol.hpp"
#include "NetworkUdpPacketPool.hpp"
#include "NetworkWinsockOwner.hpp"
#include "NetworkWinsockStorage.hpp"
#include <winsock2.h>
#include <windows.h>

namespace th105 {

void __stdcall prepare_udp_shutdown(CNetworkUDP *owner)
{
    NetworkUdpPacketStorage storage;
    storage.packet.payload[0] = TransportDisconnect;
    EnterCriticalSection(&owner->endpoint_lock.native);
    sendto(owner->socket, reinterpret_cast<const char *>(storage.packet.payload), 1, 0,
           reinterpret_cast<const sockaddr *>(&owner->primary_endpoint),
           sizeof(owner->primary_endpoint));
    LeaveCriticalSection(&owner->endpoint_lock.native);
    for (unsigned int slot = 0; slot < owner->records.size(); ++slot)
        owner->remove_peer(slot);
    owner->connection_state = TransportIdle;
}

void CNetworkUDP::shutdown()
{
    if (!running)
        return;
    prepare_udp_shutdown(this);
    running = 0;
    SetEvent(send_ready_event);

    connection_worker.wait_for_exit();
    probe_worker.wait_for_exit();

    ::shutdown(socket, 1);
    ::shutdown(socket, 0);
    closesocket(socket);

    send_worker.wait_for_exit();
    receive_worker.wait_for_exit();

    EnterCriticalSection(&g_winsock_runtime_lock.native);
    if (g_winsock_refcount > 0) {
        --g_winsock_refcount;
        if (g_winsock_refcount == 0)
            WSACleanup();
    }
    LeaveCriticalSection(&g_winsock_runtime_lock.native);
    if (request_data != 0) {
        delete[] request_data;
        request_data = 0;
    }
}

} // namespace th105
