#include "audio/WaveService.hpp"

namespace th105 {

void WaveServiceLifetime::release_buffers()
{
    for (int i=0; i<32; ++i) {
        if (buffers[i].sound_buffer != 0) {
            buffers[i].sound_buffer->release();
            buffers[i].sound_buffer=0;
        }
        if (spatial_buffers[i].spatial_buffer != 0) {
            spatial_buffers[i].spatial_buffer->release();
            spatial_buffers[i].spatial_buffer=0;
        }
        if (spatial_buffers[i].sound_buffer != 0) {
            spatial_buffers[i].sound_buffer->release();
            spatial_buffers[i].sound_buffer=0;
        }
    }
}

} // namespace th105
