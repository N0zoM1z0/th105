#include "audio/WaveService.hpp"

namespace th105 {

void WaveServiceLifetime::release_buffers()
{
    for (int i = 0; i < 32; ++i) {
        if (preallocated_buffers[i].sound_buffer != 0) {
            preallocated_buffers[i].sound_buffer->release();
            preallocated_buffers[i].sound_buffer = 0;
        }
        if (preallocated_spatial_buffers[i].spatial_buffer != 0) {
            preallocated_spatial_buffers[i].spatial_buffer->release();
            preallocated_spatial_buffers[i].spatial_buffer = 0;
        }
        if (preallocated_spatial_buffers[i].sound_buffer != 0) {
            preallocated_spatial_buffers[i].sound_buffer->release();
            preallocated_spatial_buffers[i].sound_buffer = 0;
        }
    }
}

} // namespace th105
