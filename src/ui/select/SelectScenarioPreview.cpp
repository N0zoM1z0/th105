#include "SelectScenario.hpp"

extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char *buffer, const char *format, ...);
extern "C" const char scenario_stand_path_format[];
namespace th105 {

const char *__cdecl character_key_to_name(int character);

void CSelectScenario::apply_scenario(int scenario_id)
{
    char path[260];
    unsigned int handle;
    unsigned int width;
    unsigned int height;

    g_title_resource_manager.release_texture(texture_218);
    if (scenario_id == 15)
        return;

    wsprintfA(
        path, scenario_stand_path_format, character_key_to_name(scenario_id));
    DesignTextureHandle loaded = *g_title_resource_manager.load_texture(
        &handle, path, &width, &height);
    texture_218 = loaded;
    color_21c.set_texture_options(
        loaded, 0, 0, width, height, 64, 0);
}

} // namespace th105
