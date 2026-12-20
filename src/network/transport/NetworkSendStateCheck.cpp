#include "NetworkWinsockOwner.hpp"

namespace th105 {

void CNetworkUDP::publish_callback(INetworkUDPEventProc *listener)
{
    EnterCriticalSection(&callback_lock.critical_section_04);
    callback = listener;
    LeaveCriticalSection(&callback_lock.critical_section_04);
}

bool CNetworkUDP::peer_disconnected(int slot)
{
    EnterCriticalSection(&peer_lock.critical_section_04);
    if (records[slot].slot_10 == -1) {
        LeaveCriticalSection(&peer_lock.critical_section_04);
        return true;
    }

    bool disconnected = records[slot].missed_probes > 10;
    LeaveCriticalSection(&peer_lock.critical_section_04);
    return disconnected;
}

} // namespace th105
