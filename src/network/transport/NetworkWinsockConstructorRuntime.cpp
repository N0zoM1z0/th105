#include "NetworkWinsockOwner.hpp"

#include <new>
#include <stddef.h>
#include <stdlib.h>

namespace th105 {

CNetworkWinsock::~CNetworkWinsock()
{
}

NetworkThreadHandleCtorView::~NetworkThreadHandleCtorView()
{
    wait_for_exit();
}

CNetworkUDP::CNetworkUDP()
{
    callback = 0;
    heap_buffer = 0;
    port = 0;
}

CNetworkUDP::~CNetworkUDP()
{
    if (heap_buffer != 0) {
        delete[] heap_buffer;
        heap_buffer = 0;
    }
}

typedef char NetworkThreadHandleCtorView_size[
    sizeof(NetworkThreadHandleCtorView) == 0x08 ? 1 : -1];
typedef char NetworkWinsockPolymorphicBase_size[
    sizeof(CNetworkWinsock) == 0x5c ? 1 : -1];
typedef char NetworkCriticalSectionCtorView_size[
    sizeof(NetworkCriticalSectionCtorView) == 0x1c ? 1 : -1];
typedef char NetworkPeerIndex0C_size[
    sizeof(NetworkPeerIndex0C) == 0x0c ? 1 : -1];
typedef char NetworkPendingTreeSize[sizeof(NetworkPendingTree0C)==0x0c?1:-1];
typedef char NetworkWinsockState314CtorView_size[
    sizeof(CNetworkUDP) == 0x200 ? 1 : -1];
typedef char NetworkWinsockState314CtorView_heap_offset[
    offsetof(CNetworkUDP, heap_buffer) == 0x78 ? 1 : -1];
typedef char NetworkWinsockState314CtorView_records_offset[
    offsetof(CNetworkUDP, records) == 0x108 ? 1 : -1];
typedef char NetworkWinsockState314CtorView_endpoint_offset[
    offsetof(CNetworkUDP, endpoints_14c) == 0x14c ? 1 : -1];
typedef char NetworkWinsockState314CtorView_pending_tokens_offset[
    offsetof(CNetworkUDP, pending_tokens) == 0x168 ? 1 : -1];
typedef char NetworkWinsockState314CtorView_event_offset[
    offsetof(CNetworkUDP, event_1e0) == 0x1e0 ? 1 : -1];
typedef char NetworkWinsockState314CtorView_final_critical_offset[
    offsetof(CNetworkUDP, critical_1e4) == 0x1e4 ? 1 : -1];

} // namespace th105

namespace th105 {
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void *,int);
extern "C" __declspec(dllimport) int __stdcall GetExitCodeThread(void *,unsigned long *);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);
void NetworkThreadHandleCtorView::wait_for_exit(){
 if(handle_00){
  SetThreadPriority(handle_00,15);
  unsigned long exit_code=259;
  while(exit_code==259)GetExitCodeThread(handle_00,&exit_code);
  CloseHandle(handle_00);handle_00=0;
 }
}
}

// Real member definitions share this owner CIL context.
#include "NetworkUdpPacketPool.cpp"
