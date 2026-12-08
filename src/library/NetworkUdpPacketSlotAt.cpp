#include "network/NetworkUdpPacketPool.hpp"

// Compiler-library context, excluded from authored progress. The packet pool
// calls this checked accessor out of line; compile without /GL.
template th105::NetworkUdpPacketBuffer41C *&
    std::vector<th105::NetworkUdpPacketBuffer41C *>::at(size_type);
