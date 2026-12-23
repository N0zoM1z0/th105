#include "DirectSound.hpp"
#include "audio/DirectSound.hpp"
#include "audio/DirectSoundDevice.hpp"

extern "C" __declspec(dllimport) int __stdcall MessageBoxA(
    void *window,
    const char *text,
    const char *caption,
    unsigned type);

namespace th105 {

DirectSoundGlobals g_direct_sound_globals;

static const Guid iid_direct_sound_buffer8 = {
    0x6825a449,
    0x7524,
    0x4d82,
    {0x92, 0x0f, 0x50, 0xe3, 0x6a, 0xb3, 0xab, 0x1e}
};

static const char direct_sound_error_title[] = "DSound-Error";
static const char create_sound_buffer_error[] =
    "\x83\x65\x83\x93\x83\x7c\x83\x89\x83\x8a\x83\x6f\x83\x62\x83\x74"
    "\x83\x40\x82\xcc\x90\xb6\x90\xac\x82\xc9\x8e\xb8\x94\x73";

void shutdown_direct_sound()
{
    if (g_direct_sound_globals.direct_sound_listener != 0) {
        g_direct_sound_globals.direct_sound_listener->release();
        g_direct_sound_globals.direct_sound_listener = 0;
    }
    if (g_direct_sound_globals.primary_sound_buffer != 0) {
        g_direct_sound_globals.primary_sound_buffer->release();
        g_direct_sound_globals.primary_sound_buffer = 0;
    }
    if (g_direct_sound_globals.direct_sound != 0) {
        g_direct_sound_globals.direct_sound->release();
        g_direct_sound_globals.direct_sound = 0;
    }
}

HResult __stdcall create_secondary_buffer8(
    const DirectSoundBufferDescription *description,
    DirectSoundBuffer8 **buffer)
{
    DirectSoundBuffer *temporary_buffer = 0;
    HResult result = g_direct_sound_globals.direct_sound->create_sound_buffer(
        description,
        &temporary_buffer,
        0);
    if (result < 0) {
        MessageBoxA(0, create_sound_buffer_error, direct_sound_error_title, 0);
        return result;
    }

    result = temporary_buffer->query_interface(
        &iid_direct_sound_buffer8,
        reinterpret_cast<void **>(buffer));
    temporary_buffer->release();
    return result;
}

} // namespace th105
