#include "BgmBufferRuntime.hpp"
#include <string.h>

namespace th105 {

struct DirectSoundBufferDescription36 {
    ULong size;
    ULong flags;
    ULong buffer_bytes;
    ULong reserved;
    const void *format;
    Guid algorithm;
};

typedef char DirectSoundBufferDescription36_size[
    sizeof(DirectSoundBufferDescription36) == 36 ? 1 : -1];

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
    DirectSoundBufferDescription36 description;
    memset(&description, 0, sizeof(description));
    description.size = sizeof(description);
    description.flags = 0x18088;
    description.buffer_bytes = buffer_bytes;
    description.format = format;
    if (create_secondary_buffer8(
            reinterpret_cast<const DirectSoundBufferDescription *>(&description),
            &resource_04) < 0) {
        th105::MessageBoxA(0, direct_sound_buffer8_acquire_error,
                           "DSound-Error", 0);
        return false;
    }
    return true;
}

bool CDS3DBuffer::initialize(
    const void *format, unsigned buffer_bytes)
{
    DirectSoundBufferDescription36 description;
    memset(&description, 0, sizeof(description));
    description.size = sizeof(description);
    description.flags = 0x58090;
    description.buffer_bytes = buffer_bytes;
    description.format = format;
    if (create_secondary_buffer8(
            reinterpret_cast<const DirectSoundBufferDescription *>(&description),
            &resource_04) < 0) {
        th105::MessageBoxA(0, direct_sound_buffer8_acquire_error,
                           "DSound-Error", 0);
        return false;
    }
    if (resource_04->query_interface(
            &iid_direct_sound_3d_buffer,
            reinterpret_cast<void **>(&resource_0c)) < 0) {
        th105::MessageBoxA(0, direct_sound_3d_buffer8_acquire_error,
                           "DSound-Error", 0);
        return false;
    }
    resource_0c->set_min_distance(3.0f, 1);
    return true;
}

CDSBuffer::CDSBuffer()
{
    resource_04 = 0;
    state_08 = 0;
}

CDSBuffer::~CDSBuffer()
{
    if (resource_04 != 0) {
        resource_04->release();
        resource_04 = 0;
    }
}

CDS3DBuffer::CDS3DBuffer()
{
    resource_04 = 0;
    resource_0c = 0;
}

CDS3DBuffer::~CDS3DBuffer()
{
    if (resource_0c != 0) {
        resource_0c->release();
        resource_0c = 0;
    }
    if (resource_04 != 0) {
        resource_04->release();
        resource_04 = 0;
    }
}
