#include "assets/ResourceHandleManagerLifetime.hpp"
#include "engine/CriticalSectionWrapper.cpp"

template class CHandleManager<CWaveBuffer *>;
template class CHandleManager<CDSBuffer *>;
template class CHandleManager<IDirect3DTexture9 *>;
