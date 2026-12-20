#include "battle/scenario/ScenarioData.hpp"

namespace th105 {
float __cdecl lookup_orientation_cosine(int value);
float __cdecl lookup_orientation_sine(int value);

bool ScenarioResultResource::update()
{
    if (active == 0)
        return false;

    const signed char previous_phase = phase;
    switch (phase) {
    case FadeIn:
        if (phase_frame <= 30) {
            presentation_alpha = static_cast<unsigned char>(phase_frame * 255 / 30);
            if (phase_frame == 30)
                phase = RevealRanks;
        }
        break;
    case RevealRanks:
        for (int i = 0; i < RankCount; ++i) {
            if (phase_frame >= 15 * i + 15 && phase_frame <= 15 * i + 45) {
                ::CDesignObjectBase *object = panels[i + 1];
                object->origin_x =
                    (1.0f - lookup_orientation_sine((phase_frame - 15 * i - 15) * 3)) * 640.0f;
                object->origin_y = 0.0f;
            }
            update_rank_icon(i, phase_frame - 15 * i - 15);
        }
        if (phase_frame == 75)
            phase = AwaitAdvance;
        break;
    case FadeOut:
        if (phase_frame <= 60)
            presentation_alpha = static_cast<unsigned char>((60 - phase_frame) * 255 / 60);
        for (int i = 0; i < RankCount; ++i) {
            int wave_input = (phase_frame - 10 * i - 10) * 3;
            if (wave_input >= 1 && wave_input <= 89) {
                ::CDesignObjectBase *object = panels[i + 1];
                object->origin_x =
                    (1.0f - lookup_orientation_cosine(wave_input)) * -640.0f;
                object->origin_y = 0.0f;
            }
        }
        if (phase_frame == 60)
            reset();
        break;
    default:
        return true;
    }

    if (phase == previous_phase)
        ++phase_frame;
    else
        phase_frame = 0;
    return true;
}
}
