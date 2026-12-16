#include "audio/BgmBufferRuntime.hpp"

void CDSBuffer::set_volume(long volume)
{
    if (resource_04) resource_04->set_volume(volume);
}
