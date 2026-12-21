#include "battle/collision/Collision.hpp"

namespace {
const int StageSurfaceSampleCount = 1280;
}

// World X indexes this shared height table, not the inset fighter bounds.
#pragma data_seg(".data")
float stage_surface_heights[StageSurfaceSampleCount] = {0.0f};
#pragma data_seg()

namespace th105 {

signed char Character::classify_fighter_x_boundary()
{
    if (position_x - 40.0 <= 0.0) {
        return 1;
    }
    if (position_x + 40.0 >= 1280.0) {
        return -1;
    }
    return 0;
}

int Character::stage_surface_blocks_x_move(float world_delta_x)
{
    const float destination_x = world_delta_x + position_x;
    float surface_y;
    if (destination_x <= 0.0) {
        surface_y = stage_surface_heights[0];
    } else {
        const int index = static_cast<int>(destination_x + 0.5);
        if (index >= StageSurfaceSampleCount) {
            surface_y = stage_surface_heights[StageSurfaceSampleCount - 1];
        } else {
            surface_y = stage_surface_heights[index];
        }
    }

    // This is a destination check, not a sweep of the crossed columns.
    if (position_y + 5.0 < surface_y) {
        return 1;
    }
    return 0;
}


float __fastcall stage_surface_height_at_x(::AnimationObject *object)
{
    float result;
    const float x = object->position_x;
    if (x <= 0.0f) {
        result = stage_surface_heights[0];
    } else {
        const int index = static_cast<int>(x + 0.5);
        if (index >= StageSurfaceSampleCount) {
            result = stage_surface_heights[StageSurfaceSampleCount - 1];
        } else {
            result = stage_surface_heights[index];
        }
    }
    return result;
}

} // namespace th105

void Environment::fill_stage_surface_range(
    float begin_x, float end_x, float height)
{
    // Writes truncate both endpoints and include the last column.
    int begin = static_cast<int>(begin_x);
    if (begin < 0)
        begin = 0;

    int end = static_cast<int>(end_x);
    if (end >= StageSurfaceSampleCount)
        end = StageSurfaceSampleCount - 1;

    if (begin <= end) {
        for (int index = begin; index <= end; ++index)
            stage_surface_heights[index] = height;
    }
}
