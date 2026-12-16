#pragma once

// Concrete pointer-resource CHandleManager lifetimes.
// Shared genuine critical-section member and original VC8 containers.
#include "network/NetworkUdpPacketPool.hpp"
class CWaveBuffer;
class CDSBuffer;
struct IDirect3DTexture9;

template<class T> class CHandleManager {
public:
    CHandleManager();
    virtual ~CHandleManager();
    T *acquire(th105::ResourceHandleToken &token);
    T *lookup_token(unsigned packed_token);
    void release(unsigned packed_token);
    std::deque<T> resources_04;
    std::vector<T *> slots_18;
    std::vector<unsigned> generations_28;
    std::list<unsigned> free_slots_38;
    unsigned generation_44;
    th105::NetworkUdpPacketCriticalSectionView critical_48;
};
template<class T>
CHandleManager<T>::CHandleManager() { generation_44 = 0; }
template<class T>
CHandleManager<T>::~CHandleManager() {}

namespace th105 {
typedef ::CHandleManager<IDirect3DTexture9 *> TextureManagerLayout;
typedef char ManagerSlotsOffset[offsetof(TextureManagerLayout, slots_18)==0x18?1:-1];
typedef char ManagerGenerationsOffset[offsetof(TextureManagerLayout, generations_28)==0x28?1:-1];
typedef char ManagerFreeSlotsOffset[offsetof(TextureManagerLayout, free_slots_38)==0x38?1:-1];
typedef char ManagerCriticalOffset[offsetof(TextureManagerLayout, critical_48)==0x48?1:-1];
typedef char ManagerSize[sizeof(TextureManagerLayout)==0x64?1:-1];
}
