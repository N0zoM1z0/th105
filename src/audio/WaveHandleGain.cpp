#include "audio/WaveService.hpp"

#ifndef TH105_BGM_RUNTIME_ELSEWHERE
#include "audio/BgmStreamRuntime.cpp"
#endif
#ifndef TH105_RESOURCE_TOKEN_MANAGER_EXTERNAL
#include "audio/WaveHandlePool.cpp"
#endif

namespace th105 {

extern const float bgm_minimum_gain;

void WaveServiceLifetime::set_handle_gain(unsigned handle, float gain)
{
    if (!handle) return;
    __declspec(align(8)) const float requested_gain = gain;
    float effective = master_gain * requested_gain;
    long volume = effective <= bgm_minimum_gain ? -10000 : linear_gain_to_ds_volume(effective);
    CDSBuffer *buffer = *loaded_sound_handles.lookup_token(handle);
    buffer->set_volume(volume);
}

} // namespace th105
