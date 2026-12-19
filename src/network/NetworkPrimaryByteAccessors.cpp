#include "NetworkOwners.hpp"

namespace th105 {

void CNetworkServer::set_peer_scene(signed char scene)
{
    scene_packets[1].scene = scene;
}

int CNetworkServer::peer_scene() const
{
    return scene_packets[1].scene;
}

signed char CNetworkServer::current_delay() const
{
    return adaptive_delay;
}

void CNetworkClient::set_peer_scene(signed char scene)
{
    scene_packets[0].scene = scene;
}

int CNetworkClient::peer_scene() const
{
    return scene_packets[0].scene;
}

signed char CNetworkClient::current_delay() const
{
    return delay;
}

} // namespace th105
