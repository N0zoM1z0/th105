#include "audio/BgmBuffer.hpp"

void CDSBuffer::set_volume(long volume)
{
    if (sound_buffer)
        sound_buffer->set_volume(volume);
}
