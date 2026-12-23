#include "audio/IndexedSoundEvents.hpp"
#include "audio/WaveService.hpp"
#include "ui/scene/SharedSceneBootstrap.hpp"
#include "ui/IndexedEventWaveResources.hpp"
#include <windows.h>

namespace th105 {


void __cdecl load_indexed_event_wave_resources()
{
    char path[260];
    for (int index = 0; index < 128; ++index) {
        wsprintfA(path, "data/se/%03d.wav", index);
        g_indexed_event_handles[index] = g_wave_service_lifetime.load_wave(path).value;
    }
    initialize_shared_battle_runtime();
}

} // namespace th105
