#include "NetworkWinsockOwner.hpp"

namespace th105 {

void CNetworkUDP::set_event_listener(INetworkUDPEventProc *listener)
{
    EnterCriticalSection(&callback_lock.native);
    callback = listener;
    LeaveCriticalSection(&callback_lock.native);
}

bool CNetworkUDP::peer_disconnected(int slot)
{
    EnterCriticalSection(&peer_lock.native);
    if (records[slot].slot == -1) {
        LeaveCriticalSection(&peer_lock.native);
        return true;
    }

    bool disconnected = records[slot].missed_probes > 10;
    LeaveCriticalSection(&peer_lock.native);
    return disconnected;
}

} // namespace th105
