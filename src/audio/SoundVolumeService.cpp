#include "WaveService.hpp"

namespace th105 {

void WaveServiceLifetime::dispatch_wave_handle(unsigned handle)
{
    if (handle == 0)
        return;

    CDSBuffer *record = *sound_handles_064.lookup_token(handle);
    if (record->resource_04 == 0)
        return;

    ULong status;
    record->resource_04->get_status(&status);
    if ((status & 1) != 0)
        record->resource_04->stop();
    if (record->resource_04 == 0)
        return;
    record->resource_04->set_current_position(0);
    if (record->resource_04 == 0)
        return;
    record->resource_04->play(0, 0, 0);
}

} // namespace th105
