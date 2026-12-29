#include "NetworkUdpPacketPool.hpp"

namespace th105 {

NetworkUdpPacketHandleManager::NetworkUdpPacketHandleManager()
{
    last_generation = 0;
}

NetworkUdpPacketHandleManager::~NetworkUdpPacketHandleManager()
{
}

} // namespace th105
