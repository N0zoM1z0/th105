#include "InfoManagerResources.hpp"
#include "ui/design/DesignObjects.hpp"

#include "ui/design/UiPrimitives.hpp"
#include <stddef.h>

namespace th105 {

static void read_design_object_position(
    const ::CDesignObjectBase *object,
    float *out_x,
    float *out_y)
{
    *out_x = object->position_x;
    *out_y = object->position_y;
}

void PlayerInfoPanel::emit_group_effect(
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
    offsetof(PlayerInfoPanel, effect_manager_14) == 0x14 ? 1 : -1];
typedef char BattleInfoRecordGroupsOffset[
    offsetof(PlayerInfoPanel, group_60) == 0x60 ? 1 : -1];

} // namespace th105
