#include "NetworkOwners.hpp"
#include "network/packets/NetworkSimplePackets.hpp"

namespace th105 {

void CNetworkServer::send_request_info()
{
    NetworkRequestInfo8 request;
    NetworkRequestInfo8 *packet = &request;
    transport.send_server(
        0, packet_buffer, packet->serialize(packet_buffer), 0x20, 0);
}

void CNetworkClient::send_request_info()
{
    NetworkRequestInfo8 request;
    NetworkRequestInfo8 *packet = &request;
    transport.send_client(
        packet_buffer, packet->serialize(packet_buffer), 0x50, 0);
}

} // namespace th105
