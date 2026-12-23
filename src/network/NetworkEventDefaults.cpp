#include "network/transport/NetworkUdpEvent.hpp"

// Default INetworkUDPEventProc callbacks; several vtable slots share the two
// no-op bodies.

void INetworkUDPEventProc::on_accepted(unsigned, const void *, unsigned)
{
}
void INetworkUDPEventProc::on_rejected(unsigned)
{
}
void INetworkUDPEventProc::on_primary_data(const void *, int)
{
}
void INetworkUDPEventProc::on_peer_data(unsigned, const void *, int)
{
}
int INetworkUDPEventProc::route_payload(unsigned, int *, const unsigned char *, int, void **,
                                        unsigned short *)
{
    return RoutePayloadRejected;
}
void INetworkUDPEventProc::on_peer_removed(unsigned)
{
}
