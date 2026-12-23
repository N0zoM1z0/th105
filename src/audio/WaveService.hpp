#pragma once

#include "audio/BgmBuffer.hpp"
#include "assets/ResourceHandleManagerLifetime.hpp"
#include "assets/ResourceHandleManager.hpp"
#include <stddef.h>
#include <string.h>

namespace th105 {

struct __declspec(align(4)) WaveLoadResult {
    union {
        ResourceHandleToken token;
        unsigned value;
    };
    WaveLoadResult() { memset(&token, 0, sizeof token); }
};

typedef char WaveLoadResultSize[sizeof(WaveLoadResult) == 4 ? 1 : -1];

struct WaveServiceLifetime {
    CHandleManager<CWaveBuffer *> wave_handles;
    CHandleManager<CDSBuffer *> loaded_sound_handles;
    CDSBuffer preallocated_buffers[32];
    CDS3DBuffer preallocated_spatial_buffers[32];
    // Known only from the stores in silent-buffer initialization.
    unsigned unread_silent_init_first;
    unsigned unread_silent_init_second;
    float master_gain;
    float default_buffer_gain;

    WaveServiceLifetime();
    ~WaveServiceLifetime();
    bool initialize();
    void release_buffers();
    WaveLoadResult load_wave(const char *path);
    unsigned char release_handle(unsigned handle);
    void set_master_gain(float gain);
    void set_handle_gain(unsigned handle, float gain);
    void dispatch_wave_handle(unsigned handle);
};

extern WaveServiceLifetime g_wave_service_lifetime;

typedef char WaveServiceExtent[sizeof(WaveServiceLifetime) == 0x458 ? 1 : -1];
typedef char
    WaveServiceHandlesOffset[offsetof(WaveServiceLifetime, loaded_sound_handles) == 0x64 ? 1 : -1];
typedef char
    WaveServiceBuffersOffset[offsetof(WaveServiceLifetime, preallocated_buffers) == 0xc8 ? 1 : -1];
typedef char WaveServiceSpatialOffset
    [offsetof(WaveServiceLifetime, preallocated_spatial_buffers) == 0x248 ? 1 : -1];
typedef char
    WaveServiceUnknownOffsets[offsetof(WaveServiceLifetime, unread_silent_init_first) == 0x448 &&
                                      offsetof(WaveServiceLifetime, unread_silent_init_second) ==
                                          0x44c
                                  ? 1
                                  : -1];
typedef char
    WaveServiceGainOffsets[offsetof(WaveServiceLifetime, master_gain) == 0x450 &&
                                   offsetof(WaveServiceLifetime, default_buffer_gain) == 0x454
                               ? 1
                               : -1];

} // namespace th105
