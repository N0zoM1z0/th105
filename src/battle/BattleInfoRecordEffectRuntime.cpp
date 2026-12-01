#include "BattleInfoRecordEffectRuntime.hpp"

#include "ui/UiPrimitives.hpp"
#include <stddef.h>

namespace th105 {

static void read_design_object_position(
    const UiDesignObject *object,
    float *out_x,
    float *out_y)
{
    *out_x = object->x;
    *out_y = object->y;
}

void BattleInfoRecordEffectRuntimeView::emit_group_effect_46f9f0(
    int effect_id,
    int group_index)
{
    float x;
    float y;
    read_design_object_position(group_60[group_index], &x, &y);
    signed char direction;
    if (mode_00 == 0)
        direction = 1;
    else
        direction = -1;
    effect_manager_14->spawn_effect(effect_id, x, y, direction, 1, 0);
}

typedef char BattleInfoRecordEmitterOffset[
    offsetof(BattleInfoRecordEffectRuntimeView, effect_manager_14) == 0x14 ? 1 : -1];
typedef char BattleInfoRecordGroupsOffset[
    offsetof(BattleInfoRecordEffectRuntimeView, group_60) == 0x60 ? 1 : -1];

} // namespace th105
