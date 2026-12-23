// Scene interpolation; the easing is a member call.
#include "ui/scene/SceneTimelinePlayer.hpp"

namespace th105 {

void SceneTimelinePlayer::interpolate_scene_byte(unsigned char *output, unsigned char *base,
                                                 const SceneInterpolationEntry *entry,
                                                 unsigned elapsed_ms)
{
    if (elapsed_ms >= entry->end_ms || entry->start_ms == entry->end_ms) {
        unsigned char value = entry->target.channel_low_byte;
        *output = value;
        *base = value;
    } else if (elapsed_ms <= entry->start_ms) {
        *output = *base;
    } else {
        // Interpolates against the signed target; only the end point stores its low
        // byte directly. The base is read first.
        *output = *base + (static_cast<int>(entry->target.channel_word) - *base) *
                              apply_easing(entry->easing,
                                           (elapsed_ms - entry->start_ms) /
                                               static_cast<float>(entry->end_ms - entry->start_ms));
    }
}

void SceneTimelinePlayer::interpolate_scene_float(float *output, float *base,
                                                  const SceneInterpolationEntry *entry,
                                                  unsigned elapsed_ms)
{
    if (elapsed_ms >= entry->end_ms || entry->start_ms == entry->end_ms) {
        float value = entry->target.scalar;
        *output = value;
        *base = value;
    } else if (elapsed_ms <= entry->start_ms) {
        *output = *base;
    } else {
        float progress =
            (elapsed_ms - entry->start_ms) / static_cast<float>(entry->end_ms - entry->start_ms);
        *output = (entry->target.scalar - *base) * apply_easing(entry->easing, progress) + *base;
    }
}

} // namespace th105
