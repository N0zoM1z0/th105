// JP1.06a scene interpolation. Easing is a real member call preserving ECX.
#include "SceneInterpolationRuntime.hpp"

namespace th105 {

void SceneRenderCluster::interpolate_scene_byte(
    unsigned char *output, unsigned char *base,
    const SceneInterpolationEntry24 *entry, unsigned elapsed_ms)
{
    if (elapsed_ms >= entry->end_ms || entry->start_ms == entry->end_ms) {
        unsigned char value = entry->target.channel_low_byte;
        *output = value;
        *base = value;
    } else if (elapsed_ms <= entry->start_ms) {
        *output = *base;
    } else {
        // Interpolate against the full signed target. Only the endpoint store
        // takes its low byte directly. Keep the base read first for VC8.
        *output = static_cast<unsigned char>(*base +
            (static_cast<int>(entry->target.channel_word) - *base) *
            apply_easing(entry->easing,
                static_cast<float>(elapsed_ms - entry->start_ms) /
                static_cast<float>(entry->end_ms - entry->start_ms)));
    }
}

void SceneRenderCluster::interpolate_scene_float(
    float *output, float *base,
    const SceneInterpolationEntry24 *entry, unsigned elapsed_ms)
{
    if (elapsed_ms >= entry->end_ms || entry->start_ms == entry->end_ms) {
        float value = entry->target.scalar;
        *output = value;
        *base = value;
    } else if (elapsed_ms <= entry->start_ms) {
        *output = *base;
    } else {
        float progress = static_cast<float>(elapsed_ms - entry->start_ms) /
                         static_cast<float>(entry->end_ms - entry->start_ms);
        *output = (entry->target.scalar - *base) * apply_easing(entry->easing, progress) + *base;
    }
}

} // namespace th105
