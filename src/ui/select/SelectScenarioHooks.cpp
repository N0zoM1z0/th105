#include "SelectScenario.hpp"

extern "C" void __cdecl clear_menu_objects();

namespace th105 {

void CSelectScenario::uncalled_scene_hook()
{
}

void CSelectScenario::on_scene_exit(int)
{
    clear_menu_objects();
}

} // namespace th105
