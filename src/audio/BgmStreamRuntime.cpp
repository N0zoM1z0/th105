// Archive-backed Vorbis decoding and the native DirectSound stream ring.
#ifdef TH105_WAVE_MERGED
#include "assets/FileReader.hpp"
#else
#include "assets/CsvFileLoading.cpp"
#endif
#include "audio/DirectSound.hpp"
#include "audio/BgmStreamRuntime.hpp"

// Shared DirectSound providers.
#include "audio/DirectSound.hpp"
#pragma float_control(precise, on, push)
#pragma fenv_access(on)
#pragma float_control(except, off)
// The SDK float overload must see the non-intrinsic double call and the
// floating-point environment before defining its inline conversions.
extern "C" double __cdecl log10(double);
#pragma function(log10)
#include <math.h>
namespace th105 {
static const Guid iid_direct_sound_buffer8 = {0x6825a449,0x7524,0x4d82,{0x92,0x0f,0x50,0xe3,0x6a,0xb3,0xab,0x1e}};
extern const float logarithmic_volume_scale, direct_sound_volume_units;
extern "C" const char create_sound_buffer_error[], direct_sound_error_title[];
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(void *,const char *,const char *,unsigned);
#ifndef TH105_WAVE_MERGED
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

#endif

int __stdcall linear_gain_to_ds_volume(float gain)
{
    __declspec(align(64)) const float input = gain;
    const float logarithmic_gain = log10(input);
    int volume = static_cast<int>(
        direct_sound_volume_units * logarithmic_volume_scale * logarithmic_gain);
    if (volume < -10000) {
        return -10000;
    }
    if (volume > 0) {
        return 0;
    }
    return volume;
}


}
#pragma fenv_access(off)
#pragma float_control(pop)

#ifndef TH105_DS_BUFFER_ELSEWHERE
#include "audio/DirectSoundResourceLifetime.cpp"
#endif

// Decoder callbacks and opening.
namespace th105 {
typedef unsigned long (__cdecl *OggReadCallback)(
    void *buffer,
    unsigned long item_size,
    unsigned long item_count,
    void *data_source);
typedef int (__cdecl *OggSeekCallback)(
    void *data_source,
    OggOffset offset,
    int origin);

struct OggCallbacks {
    OggReadCallback read;
    OggSeekCallback seek;
    int (__cdecl *close)(void *data_source);
    long (__cdecl *tell)(void *data_source);
};

extern unsigned long __cdecl read_ogg_data_source(
    void *buffer,
    unsigned long item_size,
    unsigned long item_count,
    void *data_source);
extern int __cdecl seek_ogg_data_source(
    void *data_source,
    OggOffset offset,
    int origin);
extern "C" int __cdecl ov_clear(OggVorbisFile *file);
extern "C" int __cdecl ov_open_callbacks(
    void *data_source,
    OggVorbisFile *file,
    const char *initial_data,
    long initial_data_size,
    OggCallbacks callbacks);
extern "C" VorbisInfo *__cdecl ov_info(OggVorbisFile *file, int link);

int __cdecl close_ogg_data_source(void *);
long __cdecl tell_ogg_data_source(void *);
OggCallbacks ogg_callbacks = {
    read_ogg_data_source,
    seek_ogg_data_source,
    close_ogg_data_source,
    tell_ogg_data_source
};

unsigned long __cdecl read_ogg_data_source(
    void *buffer,
    unsigned long item_size,
    unsigned long item_count,
    void *data_source)
{
    OggStreamSource *source = static_cast<OggStreamSource *>(data_source);
    source->reader->read(buffer, item_size * item_count);
    return source->reader->last_read_size();
}

int __cdecl seek_ogg_data_source(
    void *data_source,
    OggOffset offset,
    int origin)
{
    OggStreamSource *source = static_cast<OggStreamSource *>(data_source);
    long position;
    int reader_origin;

    switch (origin) {
    case 0:
        position = source->position_adjustment;
        reader_origin = 0;
        position += static_cast<long>(offset);
        break;
    case 1:
        position = static_cast<long>(offset);
        reader_origin = 1;
        break;
    case 2:
        position = source->position_adjustment + source->stream_size;
        reader_origin = 0;
        position += static_cast<long>(offset);
        break;
    default:
        return -1;
    }

    return source->reader->seek(position, reader_origin) == -1 ? -1 : 0;
}

int __cdecl close_ogg_data_source(void *data_source)
{
    OggStreamSource *source = static_cast<OggStreamSource *>(data_source);
    if (source->reader != 0) {
        delete source->reader;
    }
    source->reader = 0;
    return 0;
}

long __cdecl tell_ogg_data_source(void *data_source)
{
    OggStreamSource *source = static_cast<OggStreamSource *>(data_source);
    return source->reader->seek(0, 1) - source->position_adjustment;
}

bool OggStreamSource::open(const char *path)
{
    if (stream_size != 0) {
        if (reader != 0) {
            delete reader;
        }
        reader = 0;
        ov_clear(&vorbis_file);
        stream_size = 0;
    }

    if (!FileReaderOwner::open(path)) {
        return false;
    }

    stream_size = reader->size();
    position_adjustment = 0;
    if (ov_open_callbacks(this, &vorbis_file, 0, 0, ogg_callbacks) < 0) {
        if (reader != 0) {
            delete reader;
        }
        reader = 0;
        stream_size = 0;
        return false;
    }

    vorbis_info = ov_info(&vorbis_file, -1);
    wave_format.format_tag = 1;
    wave_format.channels = static_cast<unsigned short>(vorbis_info->channels);
    wave_format.samples_per_second = vorbis_info->sample_rate;
    loop_end = 0.0;
    loop_start = 0.0;
    wave_format.block_align = static_cast<unsigned short>(
        wave_format.channels * 16 / 8);
    wave_format.bits_per_sample = 16;
    wave_format.average_bytes_per_second =
        wave_format.block_align * wave_format.samples_per_second;
    wave_format.extra_size = 0;
    load_sfl_metadata(path);
    return true;
}


}

// SFL loop metadata candidate.
#pragma float_control(precise,on,push)
#pragma fenv_access(on)
#pragma float_control(except,on)
#include "assets/FileReader.hpp"

#include <new>
#include <cstdlib>
#include <cstring>

namespace th105 {

void OggStreamSource::load_sfl_metadata(const char *audio_path)
{
    char metadata_path[260];
    strcpy_s(metadata_path, sizeof(metadata_path), audio_path);

    unsigned long path_length = std::strlen(audio_path);
    metadata_path[path_length - 3] = 's';
    metadata_path[path_length - 2] = 'f';
    metadata_path[path_length - 1] = 'l';

    FileReaderOwner file;
    if (file.open(metadata_path) && file.reader->size() != 0) {

    unsigned long size = file.reader->size();
    unsigned char *data = new unsigned char[size];
    file.reader->read(data, size);

    unsigned long cue_position = 0;
    unsigned long adtl_length = 0;
    for (int index = 0; index < static_cast<int>(size - 3); index++) {
        if (data[index] == 'c' &&
            data[index + 1] == 'u' &&
            data[index + 2] == 'e') {
            cue_position = *reinterpret_cast<unsigned long *>(
                data + index + 0x10);
        } else if (data[index] == 'a' &&
                   data[index + 1] == 'd' &&
                   data[index + 2] == 't' &&
                   data[index + 3] == 'l') {
            adtl_length = *reinterpret_cast<unsigned long *>(
                data + index + 0x10);
        }
    }

    if (cue_position > 0 && adtl_length > 0) {
        unsigned long sample_rate = wave_format.samples_per_second;
        loop_start =
            static_cast<double>(cue_position) / static_cast<double>(sample_rate);
        loop_end = static_cast<double>(cue_position + adtl_length) /
                           static_cast<double>(sample_rate);
    }

    delete[] data;
    }
}

} // namespace th105

#pragma fenv_access(off)
#pragma float_control(pop)

// PCM value-lifetime candidate.
#pragma float_control(precise,on,push)
#pragma fenv_access(on)
#include <string.h>
#include <stddef.h>

// Preserve the target's qword current_time materialization before either
// read-result path. Default FP keeps that value only in extended x87 state.
#pragma float_control(except, off, push)

namespace th105 {

extern "C" long __cdecl ov_read(
    OggVorbisFile *file,
    char *buffer,
    int length,
    int big_endian,
    int word_size,
    int signed_samples,
    int *bitstream);
extern "C" double __cdecl ov_time_tell(OggVorbisFile *file);
extern "C" int __cdecl ov_time_seek(OggVorbisFile *file, double position);

unsigned int __stdcall fill_ogg_pcm_block(
    OggStreamSource *source,
    void *destination)
{
    unsigned int total = 0;
    // ov_read owns this out-parameter; the target performs no initial store.
    int bitstream;
    char *output = static_cast<char *>(destination);

    for (;;) {
        // The target uses an unsigned JB when clamping the remaining count.
        unsigned int amount = 0x8000 - total;
        if (amount >= 0x1000)
            amount = 0x1000;
        int bytes_read = ov_read(
            &source->vorbis_file,
            output + total,
            amount,
            0,
            2,
            1,
            &bitstream);
        double current_time = ov_time_tell(&source->vorbis_file);
        if (bytes_read == 0) {
            if (source->loop_end == 0.0)
                break;
            ov_time_seek(&source->vorbis_file, 0.0);
        } else {
            if (source->loop_end > 0.0 && current_time > source->loop_end) {
                ov_time_seek(
                    &source->vorbis_file,
                    current_time - source->loop_end + source->loop_start);
            }
        }
        total += bytes_read;
        if (total >= 0x8000)
            return 0x8000;
    }

    memset(output + total, 0, 0x8000 - total);
    return total;
}

typedef char OggPcmFileOffset[
    offsetof(OggStreamSource, vorbis_file) == 0x10 ? 1 : -1];
typedef char OggPcmLoopStartOffset[
    offsetof(OggStreamSource, loop_start) == 0x12e8 ? 1 : -1];
typedef char OggPcmLoopEndOffset[
    offsetof(OggStreamSource, loop_end) == 0x12f0 ? 1 : -1];

} // namespace th105

#pragma float_control(pop)

#pragma fenv_access(off)
#pragma float_control(pop)

// Stream lifetime, start, ring update and linked-stream handoff.
#include "audio/DirectSound.hpp"
#include <string>
#include <cstring>
#include <stddef.h>
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
namespace th105 {
extern const float bgm_minimum_gain;
extern "C" const char wave_lock_error[], wave_error_title[];
extern "C" double __cdecl ov_time_tell(OggVorbisFile *);
extern "C" int __cdecl ov_time_seek(OggVorbisFile *, double);
} // namespace th105

using namespace th105;

void CDSBuffer::clear()
{
    if (resource_04) {
        void *data;
        ULong bytes;
        resource_04->lock(0,0,&data,&bytes,0,0,2);
        memset(data,0,0);
        resource_04->unlock(data,bytes,0,0);
    }
}
th105::HResult CDSBuffer::stop_if_playing()
{
    if (resource_04) {
        ULong status;
        resource_04->get_status(&status);
        if (status & 1) return resource_04->stop();
    }
    return 0;
}
// The playback-worker comparison keeps this method in its own CIL module.
#ifndef TH105_BGM_SEPARATE_BUFFER_VOLUME
#include "audio/BgmBufferVolume.cpp"
#endif

void CDSBuffer::play(bool loop)
{
    if (resource_04) resource_04->play(0, 0, loop ? 1 : 0);
}
void CDSBuffer::set_current_position(th105::ULong position)
{
    if (resource_04) resource_04->set_current_position(position);
}
th105::ULong CDSBuffer::get_play_position()
{
    ULong play = ~0u, write = ~0u;
    if (resource_04) resource_04->get_current_position(&play, &write);
    return play;
}
bool CDSBuffer::load_raw(const void *source,unsigned bytes,const void *format)
{
    if(resource_04){resource_04->release();resource_04=0;}
    if(!initialize(format,bytes)){resource_04=0;return false;}
    if(source){
        void *first,*second; ULong first_size,second_size;
        if(resource_04->lock(0,bytes,&first,&first_size,&second,&second_size,2)<0) {
            th105::MessageBoxA(0,wave_lock_error,wave_error_title,0);return false;
        }
        memcpy(first,source,first_size);
        memcpy(second,static_cast<const unsigned char *>(source)+first_size,second_size);
        resource_04->unlock(first,first_size,second,second_size);
    } else clear();
    state_08=bytes;
    return true;
}

#include "audio/BgmStreamLifetime.cpp"

namespace th105 {

namespace {
const unsigned BgmNoEof = ~0u;
const int BgmRingSizeShift = 20;
const int BgmRingBytes = 1 << BgmRingSizeShift;
const int BgmRingOffsetMask = BgmRingBytes - 1;
const int BgmRefillBytes = 0x8000;
}

#ifdef TH105_BGM_START_LOCAL_OPTIMIZATION
// In the playback link, start must not pass an alignment assumption to update.
// Keep this scope local so VC8 can still infer update's private receiver.
#pragma optimize("g", off)
#endif
bool BgmStreamRuntime::start()
{
    if (!decoder.open(source_path.c_str())) return false;
    playback_buffer.load_raw(0, BgmRingBytes, &decoder.wave_format);
    float effective = master_gain_scale * stream_gain;
    long volume = effective <= bgm_minimum_gain ? -10000 : linear_gain_to_ds_volume(effective);
    BgmBufferRuntime &buffer = playback_buffer;
    if (buffer.resource_04) {
        buffer.resource_04->set_volume(volume);
        buffer.set_current_position(0);
    }
    previous_write_offset_bytes = 0;
    write_offset_bytes = 0;
    eof_offset_bytes = BgmNoEof;
    if (fade_duration_ms) fade_start_ms = timeGetTime();
    initialized = true;
    if (start_mode == BgmStartWhenReady) {
        if (start_deadline_ms == 0 || timeGetTime() > start_deadline_ms) {
            start_deadline_ms = 0;
            if (handoff_source) {
                handoff(handoff_source);
                return true;
            }
            update();
            playback_buffer.play(true);
        }
    } else update();
    return true;
}
#ifdef TH105_BGM_START_LOCAL_OPTIMIZATION
#pragma optimize("", on)
#endif

#pragma float_control(precise, on, push)
#pragma fenv_access(on)
#pragma float_control(except, off)
bool BgmStreamRuntime::update()
{
    unsigned char samples[BgmRefillBytes];
    if (!initialized) return false;
    // DirectSound reports its own cursors, separate from our refill offsets.
    ULong play_offset, device_write_offset;
    playback_buffer.resource_04->get_current_position(&play_offset, &device_write_offset);
    if (eof_offset_bytes != BgmNoEof) {
        if (play_offset > eof_offset_bytes &&
            play_offset < write_offset_bytes +
                (static_cast<unsigned>(write_offset_bytes < previous_write_offset_bytes) << BgmRingSizeShift)) {
            playback_buffer.stop_if_playing();
            if (handoff_destination != 0)
                return false;
            return true;
        }
    } else {
        if (device_write_offset >= previous_write_offset_bytes &&
            device_write_offset < write_offset_bytes +
                (static_cast<unsigned>(previous_write_offset_bytes >= write_offset_bytes) << BgmRingSizeShift)) {
            unsigned bytes = fill_ogg_pcm_block(&decoder, samples);
            if (bytes < BgmRefillBytes)
                eof_offset_bytes = (bytes + previous_write_offset_bytes) & BgmRingOffsetMask;
            void *first, *second;
            ULong first_size, second_size;
            playback_buffer.resource_04->lock(write_offset_bytes, BgmRefillBytes,
                &first, &first_size, &second, &second_size, 0);
            memcpy(first, samples, first_size);
            if (second) memcpy(second, samples + first_size, second_size);
            playback_buffer.resource_04->unlock(first, first_size, second, second_size);
            previous_write_offset_bytes = write_offset_bytes;
            write_offset_bytes = (write_offset_bytes + BgmRefillBytes) & BgmRingOffsetMask;
        }
    }
    if (start_deadline_ms) {
        unsigned now = timeGetTime();
        if (now > start_deadline_ms) {
            ULong status;
            playback_buffer.resource_04->get_status(&status);
            if (!(status & 1)) {
                playback_buffer.play(true);
            }
            start_deadline_ms = 0;
            if (fade_start_ms < now) fade_start_ms = now;
        } else if (retire_requested && handoff_destination == 0) {
            return true;
        }
        return false;
    }
    if (!fade_duration_ms) return false;
    unsigned now = timeGetTime();
    if (now <= fade_start_ms) return false;
    float progress = static_cast<float>(now - fade_start_ms) / fade_duration_ms;
    if (progress >= 1.0f) {
        float level = fade_target_gain;
        stream_gain = level;
        float effective = level * master_gain_scale;
        playback_buffer.set_volume(effective <= bgm_minimum_gain ? -10000 : linear_gain_to_ds_volume(effective));
        if (retire_requested) {
            if (handoff_destination != 0)
                return false;
            return true;
        }
        fade_duration_ms = 0;
    } else if (progress > 0.0f) {
        float level = progress * (fade_target_gain - fade_initial_gain) + fade_initial_gain;
        stream_gain = level;
        float effective = level * master_gain_scale;
        playback_buffer.set_volume(effective <= bgm_minimum_gain ? -10000 : linear_gain_to_ds_volume(effective));
    }
    return false;
}
#pragma fenv_access(off)
#pragma float_control(pop)

#pragma float_control(precise, on, push)
#pragma fenv_access(on)
#pragma float_control(except, off)
void BgmStreamRuntime::handoff(BgmStreamRuntime *source)
{
    unsigned char samples[BgmRefillBytes];
    start_mode = BgmStartWhenReady;
    if (!initialized) {
        // Keep the old stream alive while the replacement is still loading.
        handoff_source = source;
        source->handoff_destination = this;
        return;
    }
    playback_buffer.stop_if_playing();
    playback_buffer.clear();
    if (!source->initialized) return;
    ULong play_offset = source->playback_buffer.get_play_position();
    double time = ov_time_tell(&source->decoder.vorbis_file);
    previous_write_offset_bytes = source->previous_write_offset_bytes;
    write_offset_bytes = source->write_offset_bytes;
    eof_offset_bytes = source->eof_offset_bytes;
    int blocks = 0;
    if (previous_write_offset_bytes < play_offset) previous_write_offset_bytes += BgmRingBytes;
    if (write_offset_bytes < play_offset) write_offset_bytes += BgmRingBytes;
    while (write_offset_bytes > play_offset) {
        previous_write_offset_bytes -= BgmRefillBytes;
        write_offset_bytes -= BgmRefillBytes;
        ++blocks;
        time -= static_cast<double>(BgmRefillBytes) /
            static_cast<double>(decoder.wave_format.average_bytes_per_second);
        if (time <= 0.0) break;
    }
    if (previous_write_offset_bytes > BgmRingBytes) previous_write_offset_bytes += BgmRingBytes;
    if (write_offset_bytes > BgmRingBytes) write_offset_bytes += BgmRingBytes;
    ov_time_seek(&decoder.vorbis_file, time);
    while (blocks) {
        unsigned bytes = fill_ogg_pcm_block(&decoder, samples);
        if (bytes < BgmRefillBytes)
            eof_offset_bytes = (bytes + previous_write_offset_bytes) & BgmRingOffsetMask;
        void *first, *second;
        ULong first_size, second_size;
        playback_buffer.resource_04->lock(write_offset_bytes, BgmRefillBytes,
            &first, &first_size, &second, &second_size, 0);
        memcpy(first, samples, first_size);
        if (second) memcpy(second, samples + first_size, second_size);
        playback_buffer.resource_04->unlock(first, first_size, second, second_size);
        previous_write_offset_bytes = write_offset_bytes;
        write_offset_bytes = (write_offset_bytes + BgmRefillBytes) & BgmRingOffsetMask;
        --blocks;
    }
    playback_buffer.play(true);
    playback_buffer.set_current_position(source->playback_buffer.get_play_position());
    source->handoff_destination = 0;
}
#pragma fenv_access(off)
#pragma float_control(pop)
}
