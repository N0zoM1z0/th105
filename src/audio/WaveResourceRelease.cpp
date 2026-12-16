#include "audio/WaveService.hpp"

#ifndef TH105_RESOURCE_TOKEN_MANAGER_EXTERNAL
#include "audio/WaveHandlePool.cpp"
#endif

namespace th105 {

unsigned char WaveServiceLifetime::release_handle(unsigned token)
{
    if (!token)
        return false;
    if (sound_handles_064.lookup_token(token)) {
        delete *sound_handles_064.lookup_token(token);
        sound_handles_064.release(token);
        return true;
    }
    return false;
}

} // namespace th105
