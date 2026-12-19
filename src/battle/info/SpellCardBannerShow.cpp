#include "battle/spell/SpellRuntime.hpp"
#include "battle/info/SpellCardBanner.hpp"

namespace th105 {

void SpellCardBanner::show_spell_card(
    int record_id,
    int hold_frames)
{
    if (hold_frames == 0) {
        active = 0;
        return;
    }

    x = 0.0f;
    y = 360.0f;
    elapsed = 0;
    velocity_x = 12.0f;
    alpha_primary = 15;
    alpha_secondary = 5;
    name_scale = 7.0f;
    velocity_y = 21.0f;

    SpellCardRecord *record =
        spell_deck->find_local_then_common_spell_record(record_id);
    int name_length = record->name_00.size();
    int unclamped_width = name_length * 8;
    int width = unclamped_width >= 272 ? 272 : unclamped_width;

    if (!mirrored) {
        name_sprite.set_texture_options(
            record->batch_texture_handle,
            0,
            record->value_48,
            width,
            16,
            10,
            9);
    } else {
        name_sprite.set_texture_options(
            record->batch_texture_handle,
            0,
            record->value_48,
            width,
            16,
            name_length * 7 - 10,
            9);
    }
    active = 1;
    duration = hold_frames;
}

} // namespace th105
