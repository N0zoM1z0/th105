#include "battle/effects/SystemEffectManager.hpp"
#include "ui/scene/Title.hpp"
namespace th105 {
template <>
SystemEffectObject *SystemEffectManager< ::SystemEffectObject>::spawn(const char *path,
                                                                      short display_profile,
                                                                      float x, float y)
{
    SystemEffectObject *object = acquire_and_link_object();
    unsigned int width, height;
    object->resource_handle = g_title_resource_manager.load_texture(path, &width, &height).value;
    object->sprite.set_texture_options(object->resource_handle, 0, 0, width, height, 0, 0);
    object->position_x = x;
    object->position_y = y;
    object->display_profile = display_profile;
    object->reset_state();
    return object;
}
}
