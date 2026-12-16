#include "battle/BattleController.hpp"
#include "battle/BattlePhaseBlock.hpp"
#include "assets/CsvReader.hpp"
#include "assets/String28.hpp"
#include <stddef.h>
#include <string.h>

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *, const char *, ...);

namespace th105 {
const char * __cdecl character_key_to_name(int character_key);
extern "C" const char scenario_page_path_format[] = "data/scenario/%s/%03d.txt";
extern "C" const char scenario_csv_prefix[] = "data/csv/";
extern "C" const char scenario_story_suffix[] = "/story.csv";



void BattlePhaseBlock::advance_scenario_script_page_458d10()
{
    char path[260];
    wsprintfA(path, scenario_page_path_format, character_name_000.c_str(), page_index_594);
    script_068.load_story_page_4583e0(path);
    script_068.advance_until_ready_454f10();
    ++page_index_594;
}

void BattlePhaseBlock::initialize_character_story_script_458f10(
    int character_key, void *selected_input, int selected_column)
{
    const char *name = character_key_to_name(character_key);
    character_name_000.assign(name, strlen(name));
    selected_input_58c = selected_input;
    selected_column_590 = selected_column;
    page_index_594 = 0;

    String28 full_path = scenario_csv_prefix + character_name_000 + scenario_story_suffix;
    reader_038.load(full_path.c_str());
    story_character_595 = static_cast<signed char>(reader_038.next_int());
    reader_038.advance_row();
    script_068.configure(static_cast<CInputManager *>(selected_input_58c));
}
}
