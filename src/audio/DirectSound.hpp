#pragma once

#include <guiddef.h>

#include <stddef.h>
#include "audio/BgmPlaybackControl.hpp"
#include "audio/DirectSoundDevice.hpp"

namespace th105 {

typedef long HResult;
typedef unsigned long ULong;

struct UnknownInterface {
    virtual HResult __stdcall query_interface(const GUID *interface_id, void **object) = 0;
    virtual ULong __stdcall add_ref() = 0;
    virtual ULong __stdcall release() = 0;
};

struct WaveFormatEx;

struct DirectSoundBufferDescription {
    ULong size;
    ULong flags;
    ULong buffer_bytes;
    ULong reserved;
    const WaveFormatEx *format;
    GUID algorithm;
};

typedef char DirectSoundBufferDescriptionLayout[sizeof(DirectSoundBufferDescription) == 36 &&
                                                        offsetof(DirectSoundBufferDescription,
                                                                 format) == 16 &&
                                                        offsetof(DirectSoundBufferDescription,
                                                                 algorithm) == 20
                                                    ? 1
                                                    : -1];

enum DirectSoundBufferCaps {
    DsCapsPrimaryBuffer = 0x00001,
    DsCapsSoftware = 0x00008,
    DsCapsControl3D = 0x00010,
    DsCapsControlVolume = 0x00080,
    DsCapsGlobalFocus = 0x08000,
    DsCapsAccurateCursor = 0x10000,
    DsCapsDeferredLocation = 0x40000
};

const ULong DsPlayLooping = 1;
const ULong DsStatusPlaying = 1;
const ULong DsLockEntireBuffer = 2;

struct DirectSoundBuffer : UnknownInterface {};
struct DirectSoundBuffer8 : UnknownInterface {
    virtual HResult __stdcall get_caps(void *caps) = 0;
    virtual HResult __stdcall get_current_position(ULong *play, ULong *write) = 0;
    virtual HResult __stdcall get_format(void *format, ULong size, ULong *written) = 0;
    virtual HResult __stdcall get_volume(long *volume) = 0;
    virtual HResult __stdcall get_pan(long *pan) = 0;
    virtual HResult __stdcall get_frequency(ULong *frequency) = 0;
    virtual HResult __stdcall get_status(ULong *status) = 0;
    virtual HResult __stdcall initialize(void *direct_sound, const void *description) = 0;
    virtual HResult __stdcall lock(ULong offset, ULong bytes, void **audio1, ULong *bytes1,
                                   void **audio2, ULong *bytes2, ULong flags) = 0;
    virtual HResult __stdcall play(ULong reserved1, ULong priority, ULong flags) = 0;
    virtual HResult __stdcall set_current_position(ULong position) = 0;
    virtual HResult __stdcall set_format(const void *format) = 0;
    virtual HResult __stdcall set_volume(long volume) = 0;
    virtual HResult __stdcall set_pan(long pan) = 0;
    virtual HResult __stdcall set_frequency(ULong frequency) = 0;
    virtual HResult __stdcall stop() = 0;
    virtual HResult __stdcall unlock(void *audio1, ULong bytes1, void *audio2, ULong bytes2) = 0;
    virtual HResult __stdcall restore() = 0;
};
struct DirectSound3DListener8 : UnknownInterface {};

struct DirectSound8 : UnknownInterface {
    virtual HResult __stdcall create_sound_buffer(const DirectSoundBufferDescription *description,
                                                  DirectSoundBuffer **buffer,
                                                  UnknownInterface *outer_unknown) = 0;
};

struct DirectSoundGlobals {
    DirectSoundBuffer8 *primary_sound_buffer;
    DirectSound8 *direct_sound;
    DirectSound3DListener8 *direct_sound_listener;
};

extern DirectSoundGlobals g_direct_sound_globals;

HResult __stdcall create_secondary_buffer8(const DirectSoundBufferDescription *description,
                                           DirectSoundBuffer8 **buffer);
} // namespace th105
