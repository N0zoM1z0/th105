#include "InfoComboRuntime.hpp"

namespace th105 {

void InfoComboResourceRuntimeView::release_combo()
{
    design.virtual_cleanup();
}

} // namespace th105
