#include "InputCluster.hpp"

#include <cstdlib>
#include <cstring>

void CInputManagerCluster::update_player_input_counters_from_raw()
{
    // Merge each counter independently. Equal strengths keep the earlier source.
    std::memset(&hold, 0, sizeof(hold));

    for (int i = 0; i < sources.size(); i++) {
        if (std::abs(hold.horizontal) <
            std::abs(sources.begin()[i]->hold.horizontal)) {
            hold.horizontal = sources.begin()[i]->hold.horizontal;
            contributing_source_id = sources.begin()[i]->bindings.source_id;
        }
        if (std::abs(hold.vertical) <
            std::abs(sources.begin()[i]->hold.vertical)) {
            hold.vertical = sources.begin()[i]->hold.vertical;
            contributing_source_id = sources.begin()[i]->bindings.source_id;
        }
        for (int button = 0; button < 8; button++) {
            if (static_cast<unsigned>(hold.buttons[button]) <
                static_cast<unsigned>(
                    sources.begin()[i]->hold.buttons[button])) {
                contributing_source_id = sources.begin()[i]->bindings.source_id;
                hold.buttons[button] =
                    sources.begin()[i]->hold.buttons[button];
            }
        }
    }
}
