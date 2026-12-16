#include "BattlePhaseBlock.hpp"
#include "config/ScoreData.hpp"

extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char *buffer, const char *format, ...);
extern "C" const char scenario_ending_path_format[] = "data/scenario/%s/ed.txt";

namespace th105 {

int __cdecl resolve_scenario_event_name(String28 value);

void BattlePhaseBlock::load_story_ending_page()
{
    get_score_data()->record_story_event_42e750(
        resolve_scenario_event_name(
            String28(character_name_000, 0, static_cast<unsigned int>(-1))),
        selected_column_590);

    char path[260];
    wsprintfA(path, scenario_ending_path_format, character_name_000.c_str());
    script_068.load_story_page_4583e0(path);
    script_068.advance_until_ready_454f10();
}

} // namespace th105
