#include "NetworkWinsockOwner.hpp"

#include <new>
#include <stddef.h>
#include <stdlib.h>

namespace th105 {

NetworkWinsockPolymorphicBase::~NetworkWinsockPolymorphicBase()
{
}

NetworkThreadHandleCtorView::~NetworkThreadHandleCtorView()
{
    wait_for_exit();
}

NetworkWinsockState314CtorView::NetworkWinsockState314CtorView()
{
    callback_080 = 0;
    heap_buffer_078 = 0;
    port_07c = 0;
}

NetworkWinsockState314CtorView::~NetworkWinsockState314CtorView()
{
    if (heap_buffer_078 != 0) {
        delete[] heap_buffer_078;
        heap_buffer_078 = 0;
    }
}

typedef char NetworkThreadHandleCtorView_size[
    sizeof(NetworkThreadHandleCtorView) == 0x08 ? 1 : -1];
typedef char NetworkWinsockPolymorphicBase_size[
    sizeof(NetworkWinsockPolymorphicBase) == 0x5c ? 1 : -1];
typedef char NetworkCriticalSectionCtorView_size[
    sizeof(NetworkCriticalSectionCtorView) == 0x1c ? 1 : -1];
typedef char NetworkPeerIndex0C_size[
    sizeof(NetworkPeerIndex0C) == 0x0c ? 1 : -1];
typedef char NetworkPendingTreeSize[sizeof(NetworkPendingTree0C)==0x0c?1:-1];
typedef char NetworkWinsockState314CtorView_size[
    sizeof(NetworkWinsockState314CtorView) == 0x314 ? 1 : -1];
typedef char NetworkWinsockState314CtorView_heap_offset[
    offsetof(NetworkWinsockState314CtorView, heap_buffer_078) == 0x78 ? 1 : -1];
typedef char NetworkWinsockState314CtorView_records_offset[
    offsetof(NetworkWinsockState314CtorView, records_108) == 0x108 ? 1 : -1];
typedef char NetworkWinsockState314CtorView_endpoint_offset[
    offsetof(NetworkWinsockState314CtorView, endpoints_14c) == 0x14c ? 1 : -1];
typedef char NetworkWinsockState314CtorView_pending_tokens_offset[
    offsetof(NetworkWinsockState314CtorView, pending_tokens_168) == 0x168 ? 1 : -1];
typedef char NetworkWinsockState314CtorView_event_offset[
    offsetof(NetworkWinsockState314CtorView, event_1e0) == 0x1e0 ? 1 : -1];
typedef char NetworkWinsockState314CtorView_final_critical_offset[
    offsetof(NetworkWinsockState314CtorView, critical_1e4) == 0x1e4 ? 1 : -1];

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
