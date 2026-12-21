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

void PlayerInfoPanel::emit_spirit_effect(
    int effect_id,
    int orb_index)
{
    float x;
    float y;
    read_design_object_position(spirit_slot[orb_index], &x, &y);
    signed char direction;
    if (side == 0)
        direction = 1;
    else
        direction = -1;
    effects->spawn_effect(effect_id, x, y, direction, 1, 0);
}

typedef char BattleInfoRecordEmitterOffset[
    offsetof(PlayerInfoPanel, effects) == 0x14 ? 1 : -1];
typedef char BattleInfoRecordGroupsOffset[
    offsetof(PlayerInfoPanel, spirit_slot) == 0x60 ? 1 : -1];

} // namespace th105
