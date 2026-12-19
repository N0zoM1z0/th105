#pragma once

#include "battle/scenario/ScenarioData.hpp"
#include "assets/CsvContext.hpp"
#include <string>

namespace th105 {

struct BattlePhaseBlock {
    BattlePhaseBlock();
    ~BattlePhaseBlock();

    signed char run_scenario_step();
    void render_scenario();
    void advance_scenario_script_page_458d10();
    void initialize_character_story_script_458f10(
        int character_key, void *selected_input, int match_identifier);
    void parse_scenario_event_row_4591d0(void *destination);
    void load_story_ending_page();

    std::string character_name;
    std::string secondary_name;
    CsvContext reader;
    CScenarioData script;
    void *selected_input_58c;
    int selected_column_590;
    signed char page_index;
    signed char story_character;
    unsigned char reserved_596[2];
    std::list<int> source_values;
    std::list<int> destination_values;
};

typedef char BattlePhaseBlockSize[sizeof(BattlePhaseBlock) == 0x5b0 ? 1 : -1];
typedef char BattlePhaseBlockOffsets[
    offsetof(BattlePhaseBlock, reader) == 0x38 &&
    offsetof(BattlePhaseBlock, script) == 0x68 &&
    offsetof(BattlePhaseBlock, selected_column_590) == 0x590 &&
    offsetof(BattlePhaseBlock, source_values) == 0x598 &&
    offsetof(BattlePhaseBlock, destination_values) == 0x5a4 ? 1 : -1];

extern BattlePhaseBlock *g_battle_phase_block;

} // namespace th105
