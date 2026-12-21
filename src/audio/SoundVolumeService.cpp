#include "WaveService.hpp"

namespace th105 {

void WaveServiceLifetime::dispatch_wave_handle(unsigned handle)
{
    if (handle == 0)
        return;

    CDSBuffer *record = *loaded_sound_handles.lookup_token(handle);
    if (record->sound_buffer == 0)
        return;

    ULong status;
    record->sound_buffer->get_status(&status);
    if ((status & DsStatusPlaying) != 0)
        record->sound_buffer->stop();
    if (record->sound_buffer == 0)
        return;
    record->sound_buffer->set_current_position(0);
    if (record->sound_buffer == 0)
        return;
    record->sound_buffer->play(0, 0, 0);
}

} // namespace th105
