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
    if (resource_04 != 0) {
        resource_04->release();
        resource_04 = 0;
    }
    WaveData wave;
    if (!dispatch_wave_resource(&wave, path))
        return false;
    state_08 = wave.pcm_byte_count;
    if (!initialize(&wave.format_header.format, wave.pcm_byte_count))
        return false;
    void *audio1, *audio2;
    ULong bytes1, bytes2;
    if (resource_04->lock(0, state_08, &audio1, &bytes1, &audio2, &bytes2, 2) < 0) {
        th105::MessageBoxA(0, wave_lock_error, wave_error_title, 0);
        return false;
    }
    memcpy(audio1, wave.pcm_bytes, state_08);
    resource_04->unlock(audio1, bytes1, audio2, bytes2);
    return true;
}
