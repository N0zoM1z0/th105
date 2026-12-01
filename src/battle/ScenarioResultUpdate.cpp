#include "battle/ScenarioData.hpp"

namespace th105 {
float __cdecl lookup_orientation_cosine(int value);
float __cdecl lookup_orientation_sine(int value);

bool ScenarioResultResource::update()
{
    if (state_000 == 0)
        return false;

    const signed char previous_phase = phase_001;
    switch (phase_001) {
    case 0:
        if (counter_004 <= 30) {
            alpha_124 = static_cast<unsigned char>(counter_004 * 255 / 30);
            if (counter_004 == 30)
                phase_001 = 1;
        }
        break;
    case 1:
        for (int i = 0; i < 3; ++i) {
            if (counter_004 >= 15 * i + 15 && counter_004 <= 15 * i + 45) {
                ScenarioResultPositionObject *object = primary_03c[i + 1];
                object->x_04 =
                    (1.0f - lookup_orientation_sine((counter_004 - 15 * i - 15) * 3)) * 640.0f;
                object->y_08 = 0.0f;
            }
            set_entry_level(i, counter_004 - 15 * i - 15);
        }
        if (counter_004 == 75)
            phase_001 = 2;
        break;
    case 3:
        if (counter_004 <= 60)
            alpha_124 = static_cast<unsigned char>((60 - counter_004) * 255 / 60);
        for (int i = 0; i < 3; ++i) {
            int wave_input = (counter_004 - 10 * i - 10) * 3;
            if (wave_input >= 1 && wave_input <= 89) {
                ScenarioResultPositionObject *object = primary_03c[i + 1];
                object->x_04 =
                    (1.0f - lookup_orientation_cosine(wave_input)) * -640.0f;
                object->y_08 = 0.0f;
            }
        }
        if (counter_004 == 60)
            reset();
        break;
    default:
        return true;
    }

    if (phase_001 == previous_phase)
        ++counter_004;
    else
        counter_004 = 0;
    return true;
}
}
