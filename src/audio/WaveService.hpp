#pragma once

#include "audio/BgmBufferRuntime.hpp"
#include "assets/ResourceHandleManagerLifetime.hpp"
#include <stddef.h>

namespace th105 {

struct WaveServiceLifetime {
    CHandleManager<CWaveBuffer *> wave_handles_000;
    CHandleManager<CDSBuffer *> sound_handles_064;
    CDSBuffer buffers_0c8[32];
    CDS3DBuffer spatial_buffers_248[32];
    unsigned next_448, next_44c;
    float gain_450, gain_454;

    WaveServiceLifetime();
    ~WaveServiceLifetime();
    bool initialize();
    void release_buffers();
    void set_master_gain(float gain);
};

extern WaveServiceLifetime g_wave_service_lifetime;

typedef char WaveServiceExtent[sizeof(WaveServiceLifetime) == 0x458 ? 1 : -1];
typedef char WaveServiceHandlesOffset[offsetof(WaveServiceLifetime, sound_handles_064) == 0x64 ? 1 : -1];
typedef char WaveServiceBuffersOffset[offsetof(WaveServiceLifetime, buffers_0c8) == 0xc8 ? 1 : -1];
typedef char WaveServiceSpatialOffset[offsetof(WaveServiceLifetime, spatial_buffers_248) == 0x248 ? 1 : -1];
typedef char WaveServiceCountersOffset[offsetof(WaveServiceLifetime, next_448) == 0x448 ? 1 : -1];
typedef char WaveServiceGainOffset[offsetof(WaveServiceLifetime, gain_450) == 0x450 ? 1 : -1];

} // namespace th105
