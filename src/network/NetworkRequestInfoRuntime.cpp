#include "NetworkOwners.hpp"
#include "network/packets/NetworkSimplePackets.hpp"
#include "network/transport/NetworkWinsockSendClient.hpp"

namespace th105 {

void CNetworkServer::send_request_info()
{
    NetworkRequestInfo8 request;
    NetworkRequestInfo8 *packet = &request;
    sender().send_server(
        0, packet_buffer, packet->serialize(packet_buffer), 0x20, 0);
}

void CNetworkClient::send_request_info()
{
    NetworkRequestInfo8 request;
    NetworkRequestInfo8 *packet = &request;
    sender().send_client(
        packet_buffer, packet->serialize(packet_buffer), 0x50, 0);
}

} // namespace th105
