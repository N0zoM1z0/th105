#include "audio/WaveService.hpp"
#include <string.h>
#include <stddef.h>
namespace th105 {
#pragma pack(push,2)
struct WaveFormat18 {
    unsigned short format_tag, channels;
    unsigned samples_per_second, bytes_per_second;
    unsigned short block_align, bits_per_sample, extra_size;
};
#pragma pack(pop)
bool WaveServiceLifetime::initialize()
{
    unsigned char silence[0x40000];
    memset(silence,0,sizeof(silence));
    WaveFormat18 format;
    format.extra_size=0;
    format.format_tag=1;
    format.samples_per_second=44100;
    format.bits_per_sample=16;
    format.channels=1;
    format.block_align=2;
    format.bytes_per_second=88200;
    CDS3DBuffer *spatial=spatial_buffers_248;
    CDSBuffer *buffer=buffers_0c8;
    unsigned remaining=32;
    do {
        buffer->load_raw(silence,sizeof(silence),&format);
        spatial->load_raw(silence,sizeof(silence),&format);
        ++buffer;
        ++spatial;
    } while(--remaining);
    gain_450=gain_454=1.0f;
    next_448=0;
    next_44c=0;
    return true;
}
typedef char FormatSize[sizeof(WaveFormat18)==18?1:-1];
} // namespace th105
