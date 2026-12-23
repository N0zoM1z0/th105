#include "InputCluster.hpp"
#include "input/MenuInputRuntime.hpp"
#include "input/InputActiveSourceFacade.hpp"

namespace th105 {

signed char get_active_input_source()
{
    return g_combined_menu_input.get_active_source();
}

} // namespace th105
