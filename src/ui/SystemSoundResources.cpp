#include "audio/SystemSounds.hpp"
#include "audio/WaveService.hpp"
#include "ui/scene/SharedSceneBootstrap.hpp"
#include "ui/SystemSoundResources.hpp"
#include <windows.h>

namespace th105 {

void __cdecl load_system_sounds()
{
    char path[260];
    for (int index = 0; index < 128; ++index) {
        wsprintfA(path, "data/se/%03d.wav", index);
        g_system_sound_handles[index] = g_wave_service_lifetime.load_wave(path).value;
    }
    initialize_shared_battle_runtime();
}

} // namespace th105
