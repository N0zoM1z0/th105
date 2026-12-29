#include "WaveService.hpp"

#ifndef TH105_DS_BUFFER_ELSEWHERE
#include "audio/BgmStreamAllocationLinked.cpp"
#endif

namespace th105 {

WaveServiceLifetime::WaveServiceLifetime()
{
}
WaveServiceLifetime::~WaveServiceLifetime()
{
}
WaveServiceLifetime g_wave_service_lifetime;

} // namespace th105
