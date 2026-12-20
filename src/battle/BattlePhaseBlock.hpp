#pragma once

#include "battle/GameMode.hpp"
#include "battle/scenario/ScenarioData.hpp"
#include "assets/CsvContext.hpp"
#include <string>

namespace th105 {

struct BattlePhaseBlock {
    BattlePhaseBlock();
    ~BattlePhaseBlock();

    signed char run_scenario_step();
    void render_scenario();
    void load_next_story_page();
    void initialize_story(
        int character_key, CInputManager *selected_input, int selected_difficulty);
    void read_opponent_row(MatchSetup::Side *destination);
    void load_story_ending_page();
    // 0x0045A360: the next outcome code of the story's current stage.
    int consume_transition_code();
    // 0x0045A450: jump the script to a label ("Win", "Lose", "Continue").
    unsigned char select_script_label(std::string label);
    // A continued round replays the stage's outcome codes from the start.
    void restore_round_state()
    {
        transition_codes = saved_transition_codes;
        script.reset_runtime_state();
    }

    std::string character_name;
    std::string secondary_name;
    CsvContext reader;
    CScenarioData script;
    CInputManager *input_manager; // Borrowed from the active input selection.
    int difficulty;
    signed char page_index;
    // The number of stages, the first value of the character's story.csv.
    signed char page_count;
    unsigned char reserved_596[2];
    std::list<int> saved_transition_codes;
    std::list<int> transition_codes;
};

typedef char BattlePhaseBlockSize[sizeof(BattlePhaseBlock) == 0x5b0 ? 1 : -1];
typedef char BattlePhaseBlockOffsets[
    offsetof(BattlePhaseBlock, reader) == 0x38 &&
    offsetof(BattlePhaseBlock, script) == 0x68 &&
    offsetof(BattlePhaseBlock, input_manager) == 0x58c &&
    offsetof(BattlePhaseBlock, difficulty) == 0x590 &&
    offsetof(BattlePhaseBlock, page_index) == 0x594 &&
    offsetof(BattlePhaseBlock, page_count) == 0x595 &&
    offsetof(BattlePhaseBlock, saved_transition_codes) == 0x598 &&
    offsetof(BattlePhaseBlock, transition_codes) == 0x5a4 ? 1 : -1];

extern BattlePhaseBlock *g_battle_phase_block;

} // namespace th105
