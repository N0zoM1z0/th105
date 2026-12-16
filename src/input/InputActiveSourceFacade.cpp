#include "InputCluster.hpp"

namespace th105 {

extern CInputManagerCluster g_combined_menu_input;

signed char get_active_input_source_43b050()
{
    return g_combined_menu_input.get_active_source();
}

} // namespace th105
