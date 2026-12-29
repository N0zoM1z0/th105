#include "audio/WaveService.hpp"
#include "audio/WaveFormat.hpp"
#include <string.h>

namespace th105 {
bool WaveServiceLifetime::initialize()
{
    unsigned char silence[0x40000];
    memset(silence, 0, sizeof(silence));
    WaveFormatEx format;
    format.extra_size = 0;
    format.format_tag = WaveFormatPcm;
    format.samples_per_second = 44100;
    format.bits_per_sample = 16;
    format.channels = 1;
    format.block_align = 2;
    format.average_bytes_per_second = 88200;
    CDS3DBuffer *spatial = preallocated_spatial_buffers;
    CDSBuffer *buffer = preallocated_buffers;
    unsigned remaining = 32;
    do {
        buffer->load_raw(silence, sizeof(silence), &format);
        spatial->load_raw(silence, sizeof(silence), &format);
        ++buffer;
        ++spatial;
    } while (--remaining);
    master_gain = default_buffer_gain = 1.0f;
    unread_silent_init_first = 0;
    unread_silent_init_second = 0;
    return true;
}
} // namespace th105
