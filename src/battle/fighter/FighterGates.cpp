#include "battle/collision/Collision.hpp"

namespace th105 {

bool __fastcall is_state_13c_in_32_95(Character *fighter)
{
    return fighter->current_action >= 0x32 && fighter->current_action < 0x96;
}

int __fastcall is_state_13c_in_96_c7(Character *fighter)
{
    return fighter->current_action >= 0x96 && fighter->current_action < 0xc8;
}

int __fastcall is_positive_y_and_state_window(Character *fighter)
{
    return fighter->position_y > 0.0f && fighter->untech_time == 0 &&
        fighter->current_action >= 0x32 && fighter->current_action < 0x96;
}

int __fastcall is_y_at_or_below_stage_surface(::AnimationObject *object)
{
    return object->position_y <= stage_surface_height_at_x(object);
}

} // namespace th105
