#include "BgmBufferRuntime.hpp"
#include <string.h>

namespace th105 {

extern "C" __declspec(dllimport) int __stdcall MessageBoxA(
    void *, const char *, const char *, unsigned);
extern "C" const char direct_sound_buffer8_acquire_error[];
extern "C" const char direct_sound_3d_buffer8_acquire_error[];
extern const Guid iid_direct_sound_3d_buffer;

} // namespace th105

using namespace th105;

bool CDSBuffer::initialize(
    const void *format, unsigned buffer_bytes)
{
    DirectSoundBufferDescription description;
    memset(&description, 0, sizeof(description));
    description.size = sizeof(description);
    description.flags = DsCapsSoftware | DsCapsControlVolume |
        DsCapsGlobalFocus | DsCapsAccurateCursor;
    description.buffer_bytes = buffer_bytes;
    description.format = static_cast<const WaveFormatEx *>(format);
    if (create_secondary_buffer8(&description, &sound_buffer) < 0) {
        th105::MessageBoxA(0, direct_sound_buffer8_acquire_error,
                           "DSound-Error", 0);
        return false;
    }
    return true;
}

bool CDS3DBuffer::initialize(
    const void *format, unsigned buffer_bytes)
{
    DirectSoundBufferDescription description;
    memset(&description, 0, sizeof(description));
    description.size = sizeof(description);
    description.flags = DsCapsControl3D | DsCapsControlVolume |
        DsCapsGlobalFocus | DsCapsAccurateCursor | DsCapsDeferredLocation;
    description.buffer_bytes = buffer_bytes;
    description.format = static_cast<const WaveFormatEx *>(format);
    if (create_secondary_buffer8(&description, &sound_buffer) < 0) {
        th105::MessageBoxA(0, direct_sound_buffer8_acquire_error,
                           "DSound-Error", 0);
        return false;
    }
    if (sound_buffer->query_interface(
            &iid_direct_sound_3d_buffer,
            reinterpret_cast<void **>(&spatial_buffer)) < 0) {
        th105::MessageBoxA(0, direct_sound_3d_buffer8_acquire_error,
                           "DSound-Error", 0);
        return false;
    }
    spatial_buffer->set_min_distance(3.0f, 1);
    return true;
}

CDSBuffer::CDSBuffer()
{
    sound_buffer = 0;
    buffer_byte_count = 0;
}

CDSBuffer::~CDSBuffer()
{
    if (sound_buffer != 0) {
        sound_buffer->release();
        sound_buffer = 0;
    }
}

CDS3DBuffer::CDS3DBuffer()
{
    sound_buffer = 0;
    spatial_buffer = 0;
}

CDS3DBuffer::~CDS3DBuffer()
{
    if (spatial_buffer != 0) {
        spatial_buffer->release();
        spatial_buffer = 0;
    }
    if (sound_buffer != 0) {
        sound_buffer->release();
        sound_buffer = 0;
    }
}
