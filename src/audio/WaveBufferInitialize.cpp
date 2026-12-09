#include "audio/DirectSound.hpp"
#include "audio/BgmBufferRuntime.hpp"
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
// The silent buffers are the real sound buffer class. Its load_raw (4183B0)
// and clear (418610) are defined with the BGM stream runtime; the BGM start
// is load_raw's third caller, which keeps LTCG from specializing the size.
class Wave3DBufferView : public BgmBufferRuntime {
public:
    UnknownInterface *resource_0c;
};
struct WaveServiceInitializeView {
    unsigned char unknown_000[0xc8];
    BgmBufferRuntime buffers_c8[32];
    Wave3DBufferView buffers_248[32];
    unsigned next_448,next_44c;
    float gain_450,gain_454;
    bool initialize();
};
bool WaveServiceInitializeView::initialize()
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
    Wave3DBufferView *spatial=buffers_248;
    BgmBufferRuntime *buffer=buffers_c8;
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
typedef char BaseSize[sizeof(BgmBufferRuntime)==12?1:-1];
typedef char DerivedSize[sizeof(Wave3DBufferView)==16?1:-1];
typedef char ServiceSize[offsetof(WaveServiceInitializeView,gain_450)==0x450?1:-1];
}
