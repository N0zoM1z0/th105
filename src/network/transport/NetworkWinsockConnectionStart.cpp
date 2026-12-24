#include "network/transport/NetworkWinsockConnection.hpp"
#include "engine/ScopedCriticalSection.hpp"
#include <string.h>
#include <new>
#include <windows.h>
// Winsock 1 declarations: these calls go through the import thunks.
#include <winsock.h>

namespace th105 {

static void __stdcall clear_connection_endpoints(std::vector<NetworkSocketAddress> &endpoints)
{
    endpoints.clear();
}

static __forceinline bool connection_worker_active(const BattleThreadHandle &worker)
{
    if (worker.native_handle() != 0) {
        unsigned long exit_code;
        GetExitCodeThread(worker.native_handle(), &exit_code);
        return exit_code == STILL_ACTIVE;
    }
    return false;
}

bool CNetworkUDP::start_connection(const char *endpoint, unsigned short port, const void *packet,
                                   unsigned short size)
{
    if (connection_worker_active(connection_worker))
        return false;
    ScopedCriticalSection lock(&endpoint_lock);
    if (connection_state == TransportContacting || connection_state == TransportJoinPending)
        return false;
    if (size < 0xffff) {
        if (request_data)
            delete[] request_data;
        request_size = size;
        if (size) {
            request_data = new unsigned char[size];
            memcpy(request_data, packet, request_size);
        } else {
            request_data = 0;
        }
    }
    __declspec(align(8)) NetworkConnectionHandoff handoff;
    handoff.copied = 0;
    handoff.owner = this;
    handoff.data = request_data;
    handoff.size = request_size;
    if (endpoint) {
        connection_endpoint.family = 2;
        connection_endpoint.port = htons(port);
        connection_endpoint.address = inet_addr(endpoint);
        if (connection_endpoint.address == 0xffffffffU) {
            hostent *host = gethostbyname(endpoint);
            if (!host)
                return false;
            const char *const &address = host->h_addr_list[0];
            if (!address)
                return false;
            connection_endpoint.address = *reinterpret_cast<const unsigned int *>(address);
        }
    }
    published_endpoint = connection_endpoint;
    previous_endpoint = connection_endpoint;
    clear_connection_endpoints(endpoints);
    endpoints.push_back(connection_endpoint);
    connection_state = TransportContacting;
    connection_worker.start(network_winsock_connection_thread, &handoff);
    while (handoff.copied == 0)
        WaitForSingleObject(connection_worker.native_handle(), 16);
    return true;
}

} // namespace th105
