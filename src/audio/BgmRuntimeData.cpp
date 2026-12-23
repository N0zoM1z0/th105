#include "audio/DirectSound.hpp"
#include "audio/BgmRuntimeData.hpp"

namespace th105 {

extern const float bgm_minimum_gain = 0.002f;
extern const float logarithmic_volume_scale = 33.22f;
extern const float direct_sound_volume_units = 100.0f;
extern const Guid iid_direct_sound_3d_buffer = {
    0x279afa86, 0x4981, 0x11ce,
    {0xa5, 0x21, 0x00, 0x20, 0xaf, 0x0b, 0xe5, 0x60}
};

extern "C" const char direct_sound_buffer8_acquire_error[] =
    "DirectSoundBuffer8\x82\xcc\x8e\xe6\x93\xbe\x82\xc9\x8e\xb8\x94\x73";
extern "C" const char direct_sound_3d_buffer8_acquire_error[] =
    "DirectSound3DBuffer8\x82\xcc\x8e\xe6\x93\xbe\x82\xc9\x8e\xb8\x94\x73";
extern "C" const char wave_lock_error[] =
    "\x83\x6f\x83\x62\x83\x74\x83\x40\x82\xcc\x83\x8d\x83\x62\x83\x4e\x82\xc9\x8e\xb8\x94\x73";
extern "C" const char wave_error_title[] = "DSound-Error";

} // namespace th105
