#include "network/NetworkWinsockReceiveView.hpp"
#include "network/NetworkReceiveLock.hpp"
#include "platform/BattleThreadHandle.hpp"
#include <string.h>
#include <new>

namespace th105 {

extern "C" unsigned short __stdcall htons(unsigned short port);
extern "C" unsigned long __stdcall inet_addr(const char *address);
struct NetworkReceiveHostEntry {
    char *name_00;
    char **aliases_04;
    short address_type_08;
    short address_size_0a;
    char **addresses_0c;
};
extern "C" NetworkReceiveHostEntry *__stdcall gethostbyname(const char *name);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(
    void *handle, unsigned long milliseconds);

static void __stdcall clear_connection_endpoints(
    std::vector<NetworkReceiveAddress16> &endpoints)
{
    endpoints.clear();
}

char NetworkWinsockReceiveView::start_connection(const char *endpoint,
    unsigned short port, const void *packet, unsigned short size)
{
    if (connection_worker_13c.is_running())
        return 0;
    NetworkReceiveLock endpoint_lock(&endpoint_lock_0e0);
    if (state_144 == 2 || state_144 == 3)
        return 0;
    if (size < 0xffff) {
        if (request_data_078)
            delete[] request_data_078;
        request_size_07c = size;
        if (size) {
            request_data_078 = new unsigned char[size];
            memcpy(request_data_078, packet, request_size_07c);
        } else {
            request_data_078 = 0;
        }
    }
    __declspec(align(8)) NetworkConnectionHandoff10 handoff;
    handoff.copied_0c = 0;
    handoff.owner_00 = this;
    handoff.data_08 = request_data_078;
    handoff.size_04 = request_size_07c;
    if (endpoint) {
        connection_endpoint_0a0.family_00 = 2;
        connection_endpoint_0a0.port_02 = htons(port);
        connection_endpoint_0a0.address_04 = inet_addr(endpoint);
        if (connection_endpoint_0a0.address_04 == 0xffffffffU) {
            NetworkReceiveHostEntry *host = gethostbyname(endpoint);
            if (!host)
                return 0;
            const char *const &address = host->addresses_0c[0];
            if (!address)
                return 0;
            connection_endpoint_0a0.address_04 =
                *reinterpret_cast<const unsigned int *>(address);
        }
    }
    published_endpoint_03c = connection_endpoint_0a0;
    previous_endpoint_04c = connection_endpoint_0a0;
    clear_connection_endpoints(endpoints_14c);
    endpoints_14c.push_back(connection_endpoint_0a0);
    state_144 = 2;
    reinterpret_cast<BattleThreadHandle *>(&connection_worker_13c)->start(
        network_winsock_connection_thread, &handoff);
    while (handoff.copied_0c == 0)
        WaitForSingleObject(connection_worker_13c.handle_00, 16);
    return 1;
}

} // namespace th105
