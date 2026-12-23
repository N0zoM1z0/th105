// Real reader/package/CRC source context; original translation unit unknown.
#include "assets/CsvFileLoading.cpp"
#include "audio/WaveDataRuntime.cpp"
#include <cstring>
#include "audio/WaveResourceDispatch.hpp"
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
}
