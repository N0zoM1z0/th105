#include "PatResourceContracts.hpp"

#include <cstring>

namespace th105 {

FrameData::FrameData()
{
    // The real temporary clears the complete object. In the derived PAT
    // construction context VC8 removes overwritten base/vptr stores.
    std::memset(this, 0, sizeof(*this));
    render_style = PAT_FRAME_DOUBLE_SCALE;
    render_options = 0;
}

FrameData::~FrameData()
{
    if (render_options != 0)
        delete render_options;
}

CharacterFrameData::CharacterFrameData()
{
    // This destructive zeroing looks unusual, but it is the current target's
    // observed constructor body after base/member construction.
    std::memset(this, 0, sizeof(*this));
    primary_collision_box = 0;
    local_hurt_boxes.clear();
    local_attack_boxes.clear();
    attack_box_descriptors.clear();
}

CharacterFrameData::~CharacterFrameData()
{
    for (unsigned int index = 0; index < attack_box_descriptors.size(); ++index) {
        if (attack_box_descriptors[index] != 0)
            delete attack_box_descriptors[index];
    }
    if (primary_collision_box != 0)
        delete primary_collision_box;
    local_hurt_boxes.clear();
    local_attack_boxes.clear();
    attack_box_descriptors.clear();
}

} // namespace th105
