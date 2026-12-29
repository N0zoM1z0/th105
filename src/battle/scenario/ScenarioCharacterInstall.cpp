#include "battle/scenario/ScenarioData.hpp"
#include <utility>

namespace th105 {
void CScenarioData::install_character(std::string actor_key, std::string character_directory,
                                      int slot, int x, int y, unsigned char red,
                                      unsigned char green, unsigned char blue)
{
    CScenarioData &scenario = *this;
    const signed char fighter_slot = slot;
    ScenarioTextEntryDC entry;
    entry.character_directory = character_directory;
    entry.fighter_slot = fighter_slot;
    if (fighter_slot > 0) {
        entry.sprite.scale_x = -1.0f;
        entry.sprite.scale_y = 1.0f;
        entry.facing = -1;
        entry.base_x = 640 - x;
    } else {
        entry.base_x = x;
        entry.facing = 1;
    }
    entry.base_y = 480 + y;
    entry.dialogue_red = red;
    entry.dialogue_green = green;
    entry.dialogue_blue = blue;
    scenario.actors.insert(std::pair<std::string, ScenarioTextEntryDC>(actor_key, entry));
    TextFontConfig *config = &scenario.dialogue_font_config;
    config->gradient.top_red = 0xff;
    config->gradient.top_green = 0xff;
    config->gradient.top_blue = 0xff;
    config->gradient.bottom_red = entry.dialogue_red;
    config->gradient.bottom_green = entry.dialogue_green;
    config->gradient.bottom_blue = entry.dialogue_blue;
    scenario.dialogue_font.configure(config);
}
} // namespace th105
