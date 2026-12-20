#include "MenuConnectStateRuntime.hpp"

namespace th105 {

extern const NetworkProtocolKey g_connect_key;

NetworkProtocolKey __cdecl get_connect_key()
{
    return g_connect_key;
}

} // namespace th105
