#pragma once

#include <string>

namespace th105 {

// Narrow receiver view shared by the battle controller transition/reset
// paths.  The target passes the phase block in ECX for both calls.
struct ScenarioTransitionView {
    int consume_transition_code();
    unsigned char dispatch_owned_string(std::string value);
};

} // namespace th105
