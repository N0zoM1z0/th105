#include "SpellRuntime.hpp"

namespace th105 {

void PlayerIndexedCallbackView::invoke_indexed_record(
    int record_id,
    int source_token)
{
    if (source_token == 0) {
        active = 0;
        return;
    }

    angle_start = 0.0f;
    angle_end = 360.0f;
    source = 0;
    angle_step = 12.0f;
    color = 15;
    intensity = 5;
    height_scale = 7.0f;
    width_scale = 21.0f;

    SpellRecordView *record =
        spell_data->find_local_then_common_spell_record(record_id);
    int name_length = record->name_00.size();
    int unclamped_width = name_length * 8;
    int width = unclamped_width >= 272 ? 272 : unclamped_width;

    if (!alternate_alignment) {
        display_sprite.set_texture_options(
            record->batch_texture_handle,
            0,
            record->value_48,
            width,
            16,
            10,
            9);
    } else {
        display_sprite.set_texture_options(
            record->batch_texture_handle,
            0,
            record->value_48,
            width,
            16,
            name_length * 7 - 10,
            9);
    }
    active = 1;
    source_token_150 = source_token;
}

} // namespace th105
