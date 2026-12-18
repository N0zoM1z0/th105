#include "battle/SystemEffectManager.hpp"
#include "ui/Title.hpp"
namespace th105 {
template <>
SystemEffectObject *SystemEffectManager< ::SystemEffectObject>::spawn(const char *path, short mode, float x, float y)
{
    SystemEffectObject *object = acquire_and_link_object();
    unsigned int width, height;
    object->resource_handle_138 = g_title_resource_manager.load_texture(path, &width, &height).value;
    object->sprite_state.sprite.set_texture_options(object->resource_handle_138, 0, 0, width, height, 0, 0);
    object->sprite_state.position_x = x;
    object->sprite_state.position_y = y;
    object->mode_13c = mode;
    object->reset_state();
    return object;
}
}
