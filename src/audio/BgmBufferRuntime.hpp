#pragma once

#include "audio/DirectSound.hpp"

namespace th105 {

class BgmBufferRuntime {
public:
    BgmBufferRuntime();
    virtual bool initialize(const void *source, unsigned size);
    virtual ~BgmBufferRuntime();

public:
    bool load_wave_file(const char *path);
    void clear();
    HResult stop_if_playing();
    void set_volume(long volume);
    void play(bool loop);
    void set_current_position(ULong position);
    ULong get_play_position();
    bool load_raw(const void *source, unsigned bytes, const void *format);
    DirectSoundBuffer8 *resource_04;
    unsigned state_08;
};

} // namespace th105
