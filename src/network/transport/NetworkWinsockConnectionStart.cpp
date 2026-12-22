#include "network/transport/NetworkWinsockConnection.hpp"
#include "network/transport/NetworkReceiveLock.hpp"
#include <string.h>
#include <new>
#include "platform/Win32Constants.hpp"

namespace th105 {

extern "C" __declspec(dllimport) int __stdcall GetExitCodeThread(
    void *thread, unsigned long *exit_code);
extern "C" unsigned short __stdcall htons(unsigned short port);
extern "C" unsigned long __stdcall inet_addr(const char *address);
struct NetworkReceiveHostEntry {
    char *name;
    char **aliases;
    short address_type;
    short address_size;
    char **addresses;
};
extern "C" NetworkReceiveHostEntry *__stdcall gethostbyname(const char *name);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(
    void *handle, unsigned long milliseconds);

static void __stdcall clear_connection_endpoints(
    std::vector<NetworkSocketAddress> &endpoints)
{
    endpoints.clear();
}

static __forceinline bool connection_worker_active(const BattleThreadHandle &worker)
{
    if (worker.native_handle() != 0) {
        unsigned long exit_code;
        GetExitCodeThread(worker.native_handle(), &exit_code);
        return exit_code == th105::Win32StillActive;
    }
    return false;
}

char CNetworkUDP::start_connection(const char *endpoint,
    unsigned short port, const void *packet, unsigned short size)
{
    if (connection_worker_active(connection_worker))
        return 0;
    NetworkReceiveLock lock(&endpoint_lock);
    if (connection_state == TransportContacting || connection_state == TransportJoinPending)
        return 0;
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
            NetworkReceiveHostEntry *host = gethostbyname(endpoint);
            if (!host)
                return 0;
            const char *const &address = host->addresses[0];
            if (!address)
                return 0;
            connection_endpoint.address =
                *reinterpret_cast<const unsigned int *>(address);
        }
    }
    published_endpoint = connection_endpoint;
    previous_endpoint = connection_endpoint;
    clear_connection_endpoints(endpoints);
    endpoints.push_back(connection_endpoint);
    connection_state = TransportContacting;
    connection_worker.start(
        network_winsock_connection_thread, &handoff);
    while (handoff.copied == 0)
        WaitForSingleObject(connection_worker.native_handle(), 16);
    return 1;
}

} // namespace th105
