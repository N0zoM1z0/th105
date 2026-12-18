#include "audio/WaveService.hpp"

namespace th105 {

void WaveServiceLifetime::release_buffers()
{
    for (int i=0; i<32; ++i) {
        if (buffers[i].resource_04 != 0) {
            buffers[i].resource_04->release();
            buffers[i].resource_04=0;
        }
        if (spatial_buffers[i].resource_0c != 0) {
            spatial_buffers[i].resource_0c->release();
            spatial_buffers[i].resource_0c=0;
        }
        if (spatial_buffers[i].resource_04 != 0) {
            spatial_buffers[i].resource_04->release();
            spatial_buffers[i].resource_04=0;
        }
    }
}

} // namespace th105
