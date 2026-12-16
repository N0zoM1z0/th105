// Wave-service load policy in the reader/DirectSound CIL graph.
#include "audio/BgmStreamRuntime.cpp"
#include "audio/WaveDataRuntime.cpp"
#include <cstring>
#include "audio/WaveData.hpp"
#include "assets/TextureTokenManager.hpp"

#ifndef TH105_RESOURCE_TOKEN_MANAGER_EXTERNAL
// Acquisition keeps the checked slot accessor and list erase out of line.
extern template std::vector<void **>::reference
    std::vector<void **>::at(std::size_t);
extern template std::list<unsigned>::iterator
    std::list<unsigned>::erase(std::list<unsigned>::iterator);
#include "assets/TextureTokenAcquire.cpp"
#include "assets/TextureTokenRelease.cpp"
#endif

namespace th105 {
extern bool g_bootstrap_mode;
extern "C" bool __fastcall dispatch_wave_resource(WaveData *output, const char *path)
{
    if (g_bootstrap_mode) {
        unsigned length = std::strlen(path);
        char filename[260];
        strcpy_s(filename, sizeof(filename), path);
        std::memcpy(filename + length - 4, ".cv3", 4);
        return load_cv3_wave_data(output, filename);
    }
    const RiffFileName name = {path};
    return load_wave_data(name, output->data_14, output->format_00,
        output->data_size_18);
}

} // namespace th105

using namespace th105;

bool CDSBuffer::load_wave_file(const char *path)
{
    if (resource_04 != 0) {
        resource_04->release();
        resource_04 = 0;
    }
    WaveData wave;
    if (!dispatch_wave_resource(&wave, path))
        return false;
    state_08 = wave.data_size_18;
    if (!initialize(&wave.format_00, wave.data_size_18))
        return false;
    void *audio1, *audio2;
    ULong bytes1, bytes2;
    if (resource_04->lock(0, state_08, &audio1, &bytes1, &audio2, &bytes2, 2) < 0) {
        th105::MessageBoxA(0, wave_lock_error, wave_error_title, 0);
        return false;
    }
    memcpy(audio1, wave.data_14, state_08);
    resource_04->unlock(audio1, bytes1, audio2, bytes2);
    return true;
}
namespace th105 {

struct __declspec(align(4)) WaveLoadResult {
 ResourceHandleToken token;
 WaveLoadResult() { memset(&token, 0, sizeof token); }
};
typedef char WaveLoadResultSize[sizeof(WaveLoadResult) == 4 ? 1 : -1];

struct WaveLoadService {
 unsigned char first_manager_000[0x64];
 TextureTokenManager handles_064;
 unsigned char buffer_arrays_counters_0c8[0x388];
 float gain_450,gain_454;
 WaveLoadResult load_wave(const char *path);
};
typedef char WaveManagerOffset[offsetof(WaveLoadService, handles_064) == 0x64 ? 1 : -1];
typedef char GainOffset[offsetof(WaveLoadService,gain_450)==0x450?1:-1];
WaveLoadResult WaveLoadService::load_wave(const char *path) {
 WaveLoadResult result;
 void **slot=handles_064.acquire(result.token);
 *slot=new BgmBufferRuntime;
 if(!static_cast<BgmBufferRuntime *>(*slot)->load_wave_file(path)) {
  delete static_cast<BgmBufferRuntime *>(*slot);
  unsigned packed;
  memcpy(&packed, &result.token, sizeof packed);
  handles_064.release(packed);
  return WaveLoadResult();
 }
 __declspec(align(8)) const float default_gain=gain_454;
 float effective=default_gain*gain_450;
 long volume=effective<=bgm_minimum_gain?-10000:linear_gain_to_ds_volume(effective);
 static_cast<BgmBufferRuntime *>(*slot)->set_volume(volume);
 return result;
}
}
