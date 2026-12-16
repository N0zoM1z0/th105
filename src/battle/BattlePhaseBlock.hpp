#pragma once

#include "ScenarioData.hpp"
#include "assets/CsvReader.hpp"
#include "assets/String28.hpp"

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

    String28 character_name_000;
    String28 secondary_name_01c;
    CsvReader reader_038;
    CScenarioData script_068;
    void *selected_input_58c;
    int selected_column_590;
    signed char page_index_594;
    signed char story_character_595;
    unsigned char reserved_596[2];
    std::list<int> source_values_598;
    std::list<int> destination_values_5a4;
};

typedef char BattlePhaseBlockSize[sizeof(BattlePhaseBlock) == 0x5b0 ? 1 : -1];
typedef char BattlePhaseBlockOffsets[
    offsetof(BattlePhaseBlock, reader_038) == 0x38 &&
    offsetof(BattlePhaseBlock, script_068) == 0x68 &&
    offsetof(BattlePhaseBlock, selected_column_590) == 0x590 &&
    offsetof(BattlePhaseBlock, source_values_598) == 0x598 &&
    offsetof(BattlePhaseBlock, destination_values_5a4) == 0x5a4 ? 1 : -1];

extern BattlePhaseBlock *g_battle_phase_block;

} // namespace th105
