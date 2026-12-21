#include "input/ReplayStorage.hpp"

namespace th105 {

ReplayStorageSlot &ReplayStorageSlot::operator=(const ReplayStorageSlot &source)
{
    character_keys[0] = source.character_keys[0];
    character_keys[1] = source.character_keys[1];
    palettes[0] = source.palettes[0];
    palettes[1] = source.palettes[1];
    fighter_categories[0] = source.fighter_categories[0];
    fighter_categories[1] = source.fighter_categories[1];
    player_indices[0] = source.player_indices[0];
    player_indices[1] = source.player_indices[1];
    for (int side = 0; side < 2; ++side) {
        decks[side] = source.decks[side];
    }
    combo_buttons[0] = source.combo_buttons[0];
    combo_buttons[1] = source.combo_buttons[1];
    difficulty = source.difficulty;
    stage = source.stage;
    bgm_id = source.bgm_id;
    seed = source.seed;
    controls = source.controls;
    return *this;
}

} // namespace th105
