// Wave load and handle acquisition share a CIL input for strict comparison.
#ifndef TH105_BGM_RUNTIME_ELSEWHERE
#ifdef TH105_WAVE_MERGED
#define TH105_DS_BUFFER_ELSEWHERE
#endif
#include "audio/BgmStreamRuntime.cpp"
#else
#include "assets/FileReader.hpp"
#endif
#include "audio/WaveDataRuntime.cpp"
#include "assets/PaletteData.hpp"
#include "audio/DirectSoundWaveLoad.cpp"
#include "audio/WaveService.hpp"
#include <cstring>
#include "audio/BgmRuntimeData.hpp"
#include "audio/WaveResourceDispatch.hpp"

#ifndef TH105_RESOURCE_TOKEN_MANAGER_EXTERNAL
// Acquisition keeps the checked slot accessor and list erase out of line.
extern template std::vector<CDSBuffer **>::reference
    std::vector<CDSBuffer **>::at(std::size_t);
extern template std::list<unsigned>::iterator
    std::list<unsigned>::erase(std::list<unsigned>::iterator);
#include "audio/WaveHandlePool.cpp"
#endif

namespace th105 {

extern "C" bool __fastcall dispatch_wave_resource(WaveData *output, const char *path)
{
    if (g_bootstrap_mode.encoded) {
        unsigned length = std::strlen(path);
        char filename[260];
        strcpy_s(filename, sizeof(filename), path);
        std::memcpy(filename + length - 4, ".cv3", 4);
        return load_cv3_wave_data(output, filename);
    }
    const RiffFileName name = {path};
    return load_wave_data(name, output->pcm_bytes, output->format_header,
        output->pcm_byte_count);
}

WaveLoadResult WaveServiceLifetime::load_wave(const char *path)
{
    WaveLoadResult result;
    CDSBuffer **slot = loaded_sound_handles.acquire(result.token);
    *slot = new CDSBuffer;
    if (!(*slot)->load_wave_file(path)) {
        delete *slot;
        loaded_sound_handles.release(result.value);
        return WaveLoadResult();
    }
    __declspec(align(8)) const float default_gain = default_buffer_gain;
    float effective = default_gain * master_gain;
    long volume = effective <= bgm_minimum_gain ? -10000 : linear_gain_to_ds_volume(effective);
    (*slot)->set_volume(volume);
    return result;
}

} // namespace th105
