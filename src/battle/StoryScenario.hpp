#pragma once

#include "battle/GameMode.hpp"
#include "battle/scenario/ScenarioData.hpp"
#include "assets/CsvContext.hpp"
#include <string>

namespace th105 {

// Per-opponent-round values from the fifth column of story.csv. The lists
// store the full CSV integers; the Story manager keeps the active low byte.
enum StoryRoundTransitionCode {
    StoryRoundTransitionFullRate = 0,
    StoryRoundTransitionQuarterRate120 = 1,
    StoryRoundTransitionQuarterRate180 = 2
};

struct StoryScenario {
    StoryScenario();
    ~StoryScenario();

    signed char run_scenario_step();
    void render_scenario();
    void load_next_story_page();
    void initialize_story(int character_key, CInputManager *selected_input,
                          int selected_difficulty);
    void read_opponent_row(MatchSetup::Side *destination);
    void load_story_ending_page();
    // 0x0045A360: consume the next opponent round's transition code.
    int consume_transition_code();
    // 0x0045A450: jump the script to a label ("Win", "Lose", "Continue").
    unsigned char select_script_label(std::string label);
    // A continue restores the stage's transition codes from the beginning.
    void restore_round_state()
    {
        remaining_round_transition_codes = initial_round_transition_codes;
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
    std::list<int> initial_round_transition_codes;
    std::list<int> remaining_round_transition_codes;
};

typedef char StoryScenarioSize[sizeof(StoryScenario) == 0x5b0 ? 1 : -1];
typedef char
    StoryScenarioOffsets[offsetof(StoryScenario, reader) == 0x38 &&
                                 offsetof(StoryScenario, script) == 0x68 &&
                                 offsetof(StoryScenario, input_manager) == 0x58c &&
                                 offsetof(StoryScenario, difficulty) == 0x590 &&
                                 offsetof(StoryScenario, page_index) == 0x594 &&
                                 offsetof(StoryScenario, page_count) == 0x595 &&
                                 offsetof(StoryScenario, initial_round_transition_codes) == 0x598 &&
                                 offsetof(StoryScenario, remaining_round_transition_codes) == 0x5a4
                             ? 1
                             : -1];

extern StoryScenario *g_story_scenario;

} // namespace th105
