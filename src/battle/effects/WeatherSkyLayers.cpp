#include "WeatherScenery.hpp"

namespace th105 {

void WeatherScenery::update_sky_layers()
{
    std::deque<SkyLayer>::iterator entry = sky_layers.begin();
    ++entry;

    while (entry != sky_layers.end()) {
        if (entry->alpha != 0) {
            entry->alpha -= 15;
            ++entry;
        } else {
            entry = sky_layers.erase(entry);
        }
    }

    emitter.update_effects();
}

} // namespace th105
