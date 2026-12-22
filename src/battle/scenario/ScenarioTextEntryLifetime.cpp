#include "ScenarioData.hpp"

namespace th105 {

ScenarioTextEntryDC::ScenarioTextEntryDC() throw()
{
    slide_out_frames = 30;
    slide_distance = 400;
    vertical_offset = 0;
    unfocused_offset = 0;
    visible = 0;
    show_requested = 0;
    focused = 0;
    system_command_pending = 0;
    resource_handle = 0;
}

} // namespace th105
