#include "EventEffectStateData.hpp"

namespace th105 {

void EventEffectStateData::update_background_entries_469b70()
{
    std::deque<BackgroundRenderEntry>::iterator entry =
        background_entries.begin();
    ++entry;

    while (entry != background_entries.end()) {
        if (entry->alpha != 0) {
            entry->alpha -= 15;
            ++entry;
        } else {
            entry = background_entries.erase(entry);
        }
    }

    emitter.update_effects();
}

} // namespace th105
