#include "audio/BgmBufferRuntime.hpp"

namespace th105 {

void BgmBufferRuntime::set_volume(long volume)
{
    if (resource_04) resource_04->set_volume(volume);
}

} // namespace th105
