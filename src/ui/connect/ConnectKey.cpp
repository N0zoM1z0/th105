#include "MenuConnectStateRuntime.hpp"
#include "ui/connect/MenuConnectText.hpp"
#include "ui/connect/ConnectKey.hpp"

namespace th105 {

NetworkProtocolKey __cdecl get_connect_key()
{
    return g_connect_key;
}

} // namespace th105
