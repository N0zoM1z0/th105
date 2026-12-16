#include "audio/WaveService.hpp"

#ifndef TH105_WAVE_MERGED
#include "audio/BgmStreamRuntime.cpp"
#endif

namespace th105 {

extern const float bgm_minimum_gain;

#pragma float_control(precise, on, push)
#pragma fenv_access(on)
#pragma float_control(except, off)
void WaveServiceLifetime::set_master_gain(float requested_gain)
{
    __declspec(align(8)) const float gain = requested_gain;
    if (gain < 0.0f) gain_450 = 0.0f;
    else if (gain > 1.0f) gain_450 = 1.0f;
    else gain_450 = gain;
    float effective = gain_454 * gain_450;
    long volume = effective <= bgm_minimum_gain ? -10000 : linear_gain_to_ds_volume(effective);
    for (int i = 0; i < 32; ++i) {
        if (buffers_0c8[i].resource_04) buffers_0c8[i].resource_04->set_volume(volume);
        if (spatial_buffers_248[i].resource_04) spatial_buffers_248[i].resource_04->set_volume(volume);
    }
}
#pragma fenv_access(off)
#pragma float_control(pop)
}
