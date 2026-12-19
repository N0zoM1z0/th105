#include "NetworkOwners.hpp"

namespace th105 {

void CNetworkClient::update_delay(int value)
{
    send_delay(static_cast<unsigned char>(value));
}

} // namespace th105
