#pragma once

#include "audio/DirectSound.hpp"

namespace th105 {
struct DirectSound3DBuffer : UnknownInterface {
    virtual HResult __stdcall get_all_parameters(void *) = 0;
    virtual HResult __stdcall get_cone_angles(ULong *, ULong *) = 0;
    virtual HResult __stdcall get_cone_orientation(void *) = 0;
    virtual HResult __stdcall get_cone_outside_volume(long *) = 0;
    virtual HResult __stdcall get_max_distance(float *) = 0;
    virtual HResult __stdcall get_min_distance(float *) = 0;
    virtual HResult __stdcall get_mode(ULong *) = 0;
    virtual HResult __stdcall get_position(void *) = 0;
    virtual HResult __stdcall get_velocity(void *) = 0;
    virtual HResult __stdcall set_all_parameters(const void *, ULong) = 0;
    virtual HResult __stdcall set_cone_angles(ULong, ULong, ULong) = 0;
    virtual HResult __stdcall set_cone_orientation(float, float, float, ULong) = 0;
    virtual HResult __stdcall set_cone_outside_volume(long, ULong) = 0;
    virtual HResult __stdcall set_max_distance(float, ULong) = 0;
    virtual HResult __stdcall set_min_distance(float distance, ULong apply) = 0;
};
}

class CDSBuffer {
public:
    CDSBuffer();
    virtual bool initialize(const void *format, unsigned buffer_bytes);
    virtual ~CDSBuffer();

    void release_buffer()
    {
        if (sound_buffer) {
            sound_buffer->release();
            sound_buffer = 0;
        }
    }

    bool load_wave_file(const char *path);
    void clear();
    th105::HResult stop_if_playing();
    void set_volume(long volume);
    void play(bool loop);
    void set_current_position(th105::ULong position);
    th105::ULong get_play_position();
    bool load_raw(const void *source, unsigned bytes, const void *format);
    th105::DirectSoundBuffer8 *sound_buffer;
    unsigned buffer_byte_count;
};

class CDS3DBuffer : public CDSBuffer {
public:
    CDS3DBuffer();
    virtual bool initialize(const void *format, unsigned buffer_bytes);
    virtual ~CDS3DBuffer();

    th105::DirectSound3DBuffer *spatial_buffer;
};

namespace th105 {
}

typedef char CDSBufferLayout[sizeof(CDSBuffer) == 0x0c && offsetof(CDSBuffer, sound_buffer) == 4 &&
                                     offsetof(CDSBuffer, buffer_byte_count) == 8
                                 ? 1
                                 : -1];
typedef char CDS3DBufferLayout
    [sizeof(CDS3DBuffer) == 0x10 && offsetof(CDS3DBuffer, spatial_buffer) == 0x0c ? 1 : -1];
