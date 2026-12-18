#include "PatResourceContracts.hpp"

#include <cstring>

namespace th105 {

FrameData::FrameData()
{
    // The real temporary clears the complete object. In the derived PAT
    // construction context VC8 removes overwritten base/vptr stores.
    std::memset(this, 0, sizeof(*this));
    tag = 0;
    optional_mode_payload = 0;
}

FrameData::~FrameData()
{
    if (optional_mode_payload != 0)
        delete optional_mode_payload;
}

PatRecord88::PatRecord88()
{
    // This destructive zeroing looks unusual, but it is the current target's
    // observed constructor body after base/member construction.
    std::memset(this, 0, sizeof(*this));
    primary_collision_box = 0;
    group_b_collision_boxes.clear();
    group_a_collision_boxes.clear();
    group_a_descriptors.clear();
}

PatRecord88::~PatRecord88()
{
    for (unsigned int index = 0; index < group_a_descriptors.size(); ++index) {
        if (group_a_descriptors[index] != 0)
            delete group_a_descriptors[index];
    }
    if (primary_collision_box != 0)
        delete primary_collision_box;
    group_b_collision_boxes.clear();
    group_a_collision_boxes.clear();
    group_a_descriptors.clear();
}

} // namespace th105
