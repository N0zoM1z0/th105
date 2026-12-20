#include "network/transport/NetworkWinsockConnection.hpp"
#include "network/transport/NetworkReceiveLock.hpp"
#include <string.h>
#include <new>

namespace th105 {

extern "C" __declspec(dllimport) int __stdcall GetExitCodeThread(
    void *thread, unsigned long *exit_code);
extern "C" unsigned short __stdcall htons(unsigned short port);
extern "C" unsigned long __stdcall inet_addr(const char *address);
struct NetworkReceiveHostEntry {
    char *name_00;
    char **aliases;
    short address_type;
    short address_size;
    char **addresses;
};
extern "C" NetworkReceiveHostEntry *__stdcall gethostbyname(const char *name);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(
    void *handle, unsigned long milliseconds);

static void __stdcall clear_connection_endpoints(
    std::vector<NetworkReceiveAddress16> &endpoints)
{
    endpoints.clear();
}

static __forceinline bool connection_worker_active(const BattleThreadHandle &worker)
{
    if (worker.native_handle() != 0) {
        unsigned long exit_code;
        GetExitCodeThread(worker.native_handle(), &exit_code);
        return exit_code == 259;
    }
    return false;
}

char CNetworkUDP::start_connection(const char *endpoint,
    unsigned short port, const void *packet, unsigned short size)
{
    if (connection_worker_active(connection_worker))
        return 0;
    NetworkReceiveLock lock(&endpoint_lock);
    if (connection_state == 2 || connection_state == 3)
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
    __declspec(align(8)) NetworkConnectionHandoff10 handoff;
    handoff.copied = 0;
    handoff.owner = this;
    handoff.data = request_data;
    handoff.size = request_size;
    if (endpoint) {
        connection_endpoint.family_00 = 2;
        connection_endpoint.port_02 = htons(port);
        connection_endpoint.address_04 = inet_addr(endpoint);
        if (connection_endpoint.address_04 == 0xffffffffU) {
            NetworkReceiveHostEntry *host = gethostbyname(endpoint);
            if (!host)
                return 0;
            const char *const &address = host->addresses[0];
            if (!address)
                return 0;
            connection_endpoint.address_04 =
                *reinterpret_cast<const unsigned int *>(address);
        }
    }
    published_endpoint = connection_endpoint;
    previous_endpoint = connection_endpoint;
    clear_connection_endpoints(endpoints_14c);
    endpoints_14c.push_back(connection_endpoint);
    connection_state = 2;
    connection_worker.start(
        network_winsock_connection_thread, &handoff);
    while (handoff.copied == 0)
        WaitForSingleObject(connection_worker.native_handle(), 16);
    return 1;
}

} // namespace th105
