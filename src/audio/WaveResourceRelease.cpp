#include "audio/WaveService.hpp"

#ifndef TH105_RESOURCE_TOKEN_MANAGER_EXTERNAL
#include "audio/WaveHandlePool.cpp"
#endif

namespace th105 {

unsigned char WaveServiceLifetime::release_handle(unsigned token)
{
    if (!token)
        return false;
    if (loaded_sound_handles.lookup_token(token)) {
        delete *loaded_sound_handles.lookup_token(token);
        loaded_sound_handles.release(token);
        return true;
    }
    return false;
}

} // namespace th105
