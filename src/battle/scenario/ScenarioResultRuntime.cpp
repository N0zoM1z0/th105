#include "ScenarioData.hpp"
#include "ui/profile/ProfileUiInfrastructure.hpp"
#include "ui/scene/Title.hpp"

namespace th105 {

int __cdecl selector_random_roll(int limit);
extern unsigned char g_round_counter;
void draw_profile_overlay(unsigned char alpha);

void ScenarioResultResource::hide_and_reset()
{
    ::CDesignObjectBase *object = primary_03c[1];
    colors[0] = 0;
    object->origin_x = 640.0f;
    object->origin_y = 0.0f;

    object = primary_03c[2];
    colors[1] = 0;
    object->origin_x = 640.0f;
    object->origin_y = 0.0f;

    object = primary_03c[3];
    colors[2] = 0;
    object->origin_x = 640.0f;
    object->origin_y = 0.0f;

    phase = 0;
    counter_004 = 0;
    alpha_124 = 0;
    active = 0;
}

void ScenarioResultResource::add_nonnegative(
    int first, int second, int third)
{
    values[0] = first + values[0] < 0 ? 0 : first + values[0];
    values[1] = second + values[1] < 0 ? 0 : second + values[1];
    values[2] = third + values[2] < 0 ? 0 : third + values[2];
}

void ScenarioResultResource::enter_phase_three()
{
    if (active != 0 && phase == 2) {
        phase = 3;
        counter_004 = 0;
        int *value = &values[0];
        int remaining = 3;
        do {
            if (selector_random_roll(3) < *value)
                ++g_round_counter;
            ++value;
        } while (--remaining != 0);
    }
}

void ScenarioResultResource::reset()
{
    values[0] = 3;
    values[1] = 3;
    values[2] = 3;

    ::CDesignObjectBase *object = primary_03c[1];
    colors[0] = 0;
    object->origin_x = 640.0f;
    object->origin_y = 0.0f;

    object = primary_03c[2];
    colors[1] = 0;
    object->origin_x = 640.0f;
    object->origin_y = 0.0f;

    object = primary_03c[3];
    colors[2] = 0;
    object->origin_x = 640.0f;
    object->origin_y = 0.0f;

    phase = 0;
    counter_004 = 0;
    alpha_124 = 0;
    active = 0;
}

void ScenarioResultResource::set_entry_level(int index, int value)
{
    if (value > 15)
        value = 15;
    else if (value < 0)
        return;

    if (values[index] != 0) {
        colors[index] = 0xffffffffu;
        scales[index] = static_cast<float>(
            static_cast<double>(15 - value) / 7.5 + 1.0);
    } else {
        scales[index] = 1.0f;
        colors[index] =
            (static_cast<unsigned>(255 * value / 15) << 24) | 0x00ffffffu;
    }
}

void ScenarioResultResource::render()
{
    if (active == 0)
        return;
    if (alpha_124 != 0)
        draw_profile_overlay(alpha_124);
    primary_03c[0]->set_color(
        (static_cast<unsigned>(alpha_124) << 24) | 0x00ffffffu);
    reinterpret_cast<TitleDesignResource *>(&design_008)->render();

    CTile *tile = &tile_05c;
    for (unsigned int index = 0; index < 3; ++index) {
        tile->set_color(colors[index]);
        const float current_scale = scales[index];
        tile->scale_x = current_scale;
        tile->scale_y = current_scale;

        ::CDesignObjectBase *secondary =
            secondary_04c[index];
        ::CDesignObjectBase *primary =
            primary_03c[index + 1];
        const int mode = values[index];
        tile->render(
            primary->origin_x + secondary->position_x,
            secondary->position_y,
            mode,
            0);
    }
}

} // namespace th105
