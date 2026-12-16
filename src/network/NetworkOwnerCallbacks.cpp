#include "NetworkOwners.hpp"

namespace th105 {

// The protocol bodies below take the secondary receiver in ECX. A C++
// override receives the complete owner after the compiler's adjustor thunk.
// Recover the actual interface pointer before calling each protocol body.
struct ClientCallbacks {
    void configure(int flags, const void *state, int size);
    void set_option_bits(int flags);
    void dispatch_packet(const unsigned char *payload, int size);
    void handle_request(int slot, const void *payload, int size);
    int route_payload(int slot, int *code, const unsigned char *payload, int size,
        void **reply, unsigned short *reply_size);
};

struct ServerCallbacks {
    void dispatch_packet(unsigned slot, const unsigned char *payload, int size);
    int route_payload(unsigned slot, int *code, const unsigned char *payload, int size,
        void **reply, unsigned short *reply_size);
};

struct ClientSendDelayView {
    int send_delay(unsigned char delay);
};

void CNetworkServer::on_peer_data(unsigned slot, const void *payload, int size)
{
    reinterpret_cast<ServerCallbacks *>(static_cast<INetworkUDPEventProc *>(this))
        ->dispatch_packet(slot, static_cast<const unsigned char *>(payload), size);
}

int CNetworkServer::route_payload(unsigned slot, int *code, const unsigned char *payload,
    int size, void **reply, unsigned short *reply_size)
{
    return reinterpret_cast<ServerCallbacks *>(static_cast<INetworkUDPEventProc *>(this))
        ->route_payload(slot, code, payload, size, reply, reply_size);
}

void CNetworkClient::on_accepted(unsigned code, const void *payload, unsigned size)
{
    reinterpret_cast<ClientCallbacks *>(static_cast<INetworkUDPEventProc *>(this))
        ->configure(code, payload, size);
}

void CNetworkClient::on_rejected(unsigned code)
{
    reinterpret_cast<ClientCallbacks *>(static_cast<INetworkUDPEventProc *>(this))
        ->set_option_bits(code);
}

void CNetworkClient::on_primary_data(const void *payload, int size)
{
    reinterpret_cast<ClientCallbacks *>(static_cast<INetworkUDPEventProc *>(this))
        ->dispatch_packet(static_cast<const unsigned char *>(payload), size);
}

void CNetworkClient::on_peer_data(unsigned slot, const void *payload, int size)
{
    reinterpret_cast<ClientCallbacks *>(static_cast<INetworkUDPEventProc *>(this))
        ->handle_request(slot, payload, size);
}

int CNetworkClient::route_payload(unsigned slot, int *code, const unsigned char *payload,
    int size, void **reply, unsigned short *reply_size)
{
    return reinterpret_cast<ClientCallbacks *>(static_cast<INetworkUDPEventProc *>(this))
        ->route_payload(slot, code, payload, size, reply, reply_size);
}

void CNetworkClient::update_delay(int value)
{
    reinterpret_cast<ClientSendDelayView *>(this)->send_delay(static_cast<unsigned char>(value));
}

} // namespace th105
