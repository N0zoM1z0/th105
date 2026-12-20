#pragma once

// Concrete pointer-resource CHandleManager lifetimes.
// Shared genuine critical-section member and original VC8 containers.
#include "assets/ResourceHandleManager.hpp"
#include "engine/CriticalSectionWrapper.hpp"
#include <deque>
#include <list>
#include <vector>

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
    std::vector<T *> slots;
    std::vector<unsigned> generations;
    std::list<unsigned> free_slots;
    unsigned generation_44;
    th105::CriticalSectionWrapper critical;
};
template<class T>
CHandleManager<T>::CHandleManager() { generation_44 = 0; }
template<class T>
CHandleManager<T>::~CHandleManager() {}

namespace th105 {
typedef ::CHandleManager<IDirect3DTexture9 *> TextureManagerLayout;
typedef char ManagerSlotsOffset[offsetof(TextureManagerLayout, slots)==0x18?1:-1];
typedef char ManagerGenerationsOffset[offsetof(TextureManagerLayout, generations)==0x28?1:-1];
typedef char ManagerFreeSlotsOffset[offsetof(TextureManagerLayout, free_slots)==0x38?1:-1];
typedef char ManagerCriticalOffset[offsetof(TextureManagerLayout, critical)==0x48?1:-1];
typedef char ManagerSize[sizeof(TextureManagerLayout)==0x64?1:-1];
}
