#include "battle/info/InfoLongRecordRuntime.hpp"
#include "ui/scene/Title.hpp"

namespace th105 {
extern DesignTextureHandle g_common_spell_extra_handle;

void InfoLongRecord154Runtime::bind_432550(void *resource, unsigned char side)
{
    InfoLongRecord154Runtime &record = *this;
    record.resource_000 = resource;
    record.mirrored = side;

    unsigned width, height;
    g_title_resource_manager.get_texture_size(
        g_common_spell_extra_handle, &width, &height);
    record.primary_004.set_texture(
        g_common_spell_extra_handle, 0, 0, width, height);

    record.active = 0;
    record.alpha_primary = 0;
    record.alpha_secondary = 0;
    record.timer_12c = 0;
}
}
