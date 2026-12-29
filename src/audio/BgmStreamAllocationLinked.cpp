#include "engine/CCriticalSection.cpp"
#include "DirectSoundResourceLifetime.cpp"
#include "audio/BgmHandleResult.hpp"
#include "assets/ResourceHandleManager.hpp"
#include "engine/CCriticalSection.hpp"
#include <string>
#include <vector>
#include <list>
#include <new>
// Make the real reader cleanup visible to the lifetime comparison TUs.
#define TH105_FILE_READER_OWNER_DTOR_VISIBLE
#include "audio/BgmStreamLifetime.cpp"
#undef TH105_FILE_READER_OWNER_DTOR_VISIBLE
#include "audio/BgmService.hpp"
#include "audio/DirectSoundDevice.hpp"
#include "audio/DirectSound.hpp"
namespace th105 {
static const GUID bgm_buffer_iid = {
    0x6825a449, 0x7524, 0x4d82, {0x92, 0x0f, 0x50, 0xe3, 0x6a, 0xb3, 0xab, 0x1e}};
HResult __stdcall create_secondary_buffer8(const DirectSoundBufferDescription *description,
                                           DirectSoundBuffer8 **buffer)
{
    DirectSoundBuffer *temporary = 0;
    HResult result =
        g_direct_sound_globals.direct_sound->create_sound_buffer(description, &temporary, 0);
    if (result < 0) {
        MessageBoxA(0, create_sound_buffer_error, direct_sound_error_title, 0);
        return result;
    }
    result = temporary->query_interface(&bgm_buffer_iid, reinterpret_cast<void **>(buffer));
    temporary->release();
    return result;
}
} // namespace th105

#include "audio/BgmStreamAllocation.cpp"
#include "audio/BgmStreamRelease.cpp"
#include "audio/BgmServiceLookup.cpp"
