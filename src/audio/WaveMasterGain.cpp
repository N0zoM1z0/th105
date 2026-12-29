#include "audio/WaveService.hpp"
#include "audio/BgmData.hpp"

#ifndef TH105_WAVE_MERGED
#include "audio/BgmStream.cpp"
#endif

namespace th105 {

#pragma float_control(precise, on, push)
#pragma fenv_access(on)
#pragma float_control(except, off)
void WaveServiceLifetime::set_master_gain(float requested_gain)
{
    __declspec(align(8)) const float gain = requested_gain;
    if (gain < 0.0f)
        master_gain = 0.0f;
    else if (gain > 1.0f)
        master_gain = 1.0f;
    else
        master_gain = gain;
    float effective = default_buffer_gain * master_gain;
    long volume = effective <= bgm_minimum_gain ? -10000 : linear_gain_to_ds_volume(effective);
    for (int i = 0; i < 32; ++i) {
        if (preallocated_buffers[i].sound_buffer)
            preallocated_buffers[i].sound_buffer->set_volume(volume);
        if (preallocated_spatial_buffers[i].sound_buffer)
            preallocated_spatial_buffers[i].sound_buffer->set_volume(volume);
    }
}
#pragma fenv_access(off)
#pragma float_control(pop)
}
