#include "audio/BgmBufferRuntime.hpp"
#include "audio/WaveData.hpp"
#include <string.h>

namespace th105 {
extern "C" bool __fastcall dispatch_wave_resource(WaveData *, const char *);
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(
    void *, const char *, const char *, unsigned);
extern "C" const char wave_lock_error[], wave_error_title[];
}

bool CDSBuffer::load_wave_file(const char *path)
{
    using namespace th105;
    if (sound_buffer != 0) {
        sound_buffer->release();
        sound_buffer = 0;
    }
    WaveData wave;
    if (!dispatch_wave_resource(&wave, path))
        return false;
    buffer_byte_count = wave.pcm_byte_count;
    if (!initialize(&wave.format_header.format, wave.pcm_byte_count))
        return false;
    void *audio1, *audio2;
    ULong bytes1, bytes2;
    if (sound_buffer->lock(0, buffer_byte_count, &audio1, &bytes1, &audio2, &bytes2, DsLockEntireBuffer) < 0) {
        th105::MessageBoxA(0, wave_lock_error, wave_error_title, 0);
        return false;
    }
    memcpy(audio1, wave.pcm_bytes, buffer_byte_count);
    sound_buffer->unlock(audio1, bytes1, audio2, bytes2);
    return true;
}
