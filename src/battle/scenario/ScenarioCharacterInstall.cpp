#include "battle/scenario/ScenarioData.hpp"
#include <utility>

namespace th105 {
void CScenarioData::install_character(
    std::string actor_key, std::string character_directory,
    int slot, int x, int y, unsigned char red, unsigned char green, unsigned char blue)
{
    CScenarioData &s = *this;
    const signed char fighter_slot = static_cast<signed char>(slot);
    ScenarioTextEntryDC entry;
    entry.character_directory = character_directory;
    entry.fighter_slot = fighter_slot;
    if (fighter_slot > 0) {
        entry.sprite_004.scale_x = -1.0f;
        entry.sprite_004.scale_y = 1.0f;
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
    s.actors.insert(std::pair<std::string, ScenarioTextEntryDC>(actor_key, entry));
    TextFontConfig128 *config = &s.dialogue_font_config;
    config->colors[0] = 0xff;
    config->colors[2] = 0xff;
    config->colors[4] = 0xff;
    config->colors[1] = entry.dialogue_red;
    config->colors[3] = entry.dialogue_green;
    config->colors[5] = entry.dialogue_blue;
    s.dialogue_font.configure(config);
}
} // namespace th105
