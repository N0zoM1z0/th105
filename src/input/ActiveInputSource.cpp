#include "InputCluster.hpp"
#include "input/MenuInput.hpp"
#include "input/ActiveInputSource.hpp"

namespace th105 {

signed char get_active_input_source()
{
    return g_combined_menu_input.get_active_source();
}

} // namespace th105
