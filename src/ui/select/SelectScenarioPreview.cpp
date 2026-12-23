#include "ui/select/SelectConstructor.hpp"
#include "SelectScenario.hpp"
#include "battle/scenario/ScenarioEventNameResolver.hpp"
#include "ui/menu/MenuSceneData.hpp"

extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char *buffer, const char *format, ...);
namespace th105 {

void CSelectScenario::apply_scenario(int scenario_id)
{
    char path[260];
    unsigned int width;
    unsigned int height;

    g_title_resource_manager.release_texture(stand_texture);
    if (scenario_id == CSelect::RANDOM_CHARACTER_ID)
        return;

    wsprintfA(
        path, scenario_stand_path_format, character_key_to_name(scenario_id));
    stand_texture = g_title_resource_manager.load_texture(
        path, &width, &height);
    stand_image.set_texture_options(
        stand_texture, 0, 0, width, height, 64, 0);
}

} // namespace th105
