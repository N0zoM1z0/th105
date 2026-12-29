#include "assets/ResourceHandleManagerLifetime.hpp"
#include "engine/CCriticalSection.cpp"

template class CHandleManager<CWaveBuffer *>;
template class CHandleManager<CDSBuffer *>;
template class CHandleManager<IDirect3DTexture9 *>;
