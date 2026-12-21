#include "SceneRenderClusterRuntime.hpp"

namespace th105 {

void SceneRenderCluster::clear_timeline_content()
{
    pending_timeline_events.clear();
    pictures_in_draw_order.clear();
    pictures_by_id.clear();
    timeline_script.clear_commands();
}

} // namespace th105
